# SPDX-License-Identifier: GPL-3.0-or-later
"""Invocation-local reuse of immutable-input binary inspections, never execution.

Only explicitly installed, already loaded tools/verify_*.py functions are reused.
Their aliases share one cache. Mutable arguments bypass it, exceptions are not
cached, and every result crosses a defensive-copy boundary. No state persists
between processes. run_evidence.py adds source/input/runner identity guards.
"""
import copy
import functools
from pathlib import Path
import struct
import sys
import time


def immutable_key(value):
    """Keep bool/int, signed zero and exact float bits distinct; reject subclasses."""
    kind = type(value)
    if kind in (bytes, str, int, bool, type(None)):
        return kind.__name__, value
    if kind is float:
        return 'float', struct.pack('!d', value)
    raise TypeError('Mutable or unsupported inspection argument')


class InspectionReuse:
    def __init__(self):
        self._wrappers = {}
        self._originals = {}
        self._stats = {'hits': 0, 'misses': 0, 'bypasses': 0,
                       'nested_inspection_seconds': 0.0, 'copy_seconds': 0.0}

    @property
    def stats(self):
        return {**self._stats, 'functions': len(self._wrappers)}

    def wrap(self, function):
        if function in self._originals:
            return function
        if function in self._wrappers:
            return self._wrappers[function]
        cache = {}

        def clone(value):
            start = time.monotonic()
            result = copy.deepcopy(value)
            self._stats['copy_seconds'] += time.monotonic() - start
            return result

        @functools.wraps(function)
        def call(*args, **kwargs):
            try:
                key = (tuple(map(immutable_key, args)),
                       tuple((name, immutable_key(value)) for name, value in sorted(kwargs.items())))
            except TypeError:
                self._stats['bypasses'] += 1
                return function(*args, **kwargs)
            if key in cache:
                self._stats['hits'] += 1
                return clone(cache[key])
            self._stats['misses'] += 1
            start = time.monotonic()
            result = function(*args, **kwargs)
            # Inclusive nested calls overlap. This is diagnostic cost, not wall time.
            self._stats['nested_inspection_seconds'] += time.monotonic() - start
            cache[key] = clone(result)
            return clone(cache[key])

        self._wrappers[function] = call
        self._originals[call] = function
        return call

    def install_loaded_verifiers(self, tools_directory):
        directory = Path(tools_directory).resolve()
        for module in list(sys.modules.values()):
            if module is None:
                continue
            for name, function in list(vars(module).items()):
                if not callable(function) or getattr(function, '__name__', '') != 'verify':
                    continue
                owner = sys.modules.get(getattr(function, '__module__', ''))
                filename = getattr(owner, '__file__', None)
                if not filename:
                    continue
                path = Path(filename).resolve()
                if path.parent == directory and path.name.startswith('verify_') and path.suffix == '.py':
                    setattr(module, name, self.wrap(function))

    def restore(self):
        # Also restore aliases imported while the context was active.
        for module in list(sys.modules.values()):
            if module is None:
                continue
            for name, function in list(vars(module).items()):
                if callable(function):
                    try:
                        original = self._originals.get(function)
                    except TypeError:  # An unrelated unhashable callable.
                        continue
                    if original is not None:
                        setattr(module, name, original)

    def __enter__(self):
        return self

    def __exit__(self, *exception):
        self.restore()

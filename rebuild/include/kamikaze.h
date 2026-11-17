/*
**	Command & Conquer Red Alert 2
**	The kamikaze tracker: missiles spawned by a launcher fly at a cell until they hit it.
**
**	Lane R (rebuild trial), written without adopted text: the layout from the executable
**	(the constructor's stores and the 8-byte records it allocates), names from the symbol
**	tables. See rebuild/manifest/provenance.csv, class c.
*/
#pragma once

#include "win.h"
#include "timer.h"
#include "ftimer.h"
#include "vector.h"

class AbstractClass;
class AircraftClass;
class CellClass;
struct IStream;

/*
**	One missile and the cell it flies at.
*/
class KamikazeControl
{
	public:
		AircraftClass * Unit;
		CellClass * Cell;
};


class KamikazeTrackerClass
{
	public:
		KamikazeTrackerClass(void);
		~KamikazeTrackerClass(void);

		void Add(AircraftClass * missile, AbstractClass * target);
		void AI(void);
		void Detach(AbstractClass * target);
		void Clear(void);

		HRESULT Save(IStream * stream);
		HRESULT Load(IStream * stream);

		/*
		**	The missiles are steered again whenever this runs out (the spawn manager
		**	shortens it when it lets its missiles go).
		*/
		CDTimerClass<FrameTimerClass> UpdateTimer;

		DynamicVectorClass<KamikazeControl *> Nodes;
};

extern KamikazeTrackerClass KamikazeTracker;

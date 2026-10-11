// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Bytes.hpp"
#include "sim/Drive.hpp"
namespace ra2 {
// Read data tables only; no original code is loaded or executed by the application.
std::shared_ptr<const DriveData> readDriveData(const Data& executable);
}

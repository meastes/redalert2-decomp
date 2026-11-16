
// ---------------------------------------------------------------------------------------------
// NON-EXACT NATIVE DRAFTS (lane Y3): functions unmatched in the YR tree, the text TibSun's
// (TibSun archive code/house.cpp; SPDX GPL-3.0-or-later, Copyright 2025 Electronic Arts Inc. and
// OpenTS contributors, EA's GPL section 7 terms; THIRD_PARTY.md); native changes are marked
// NATIVE. Behaviour code for the native build; never part of an exact build.
// ---------------------------------------------------------------------------------------------

void HouseClass::Update_Present_Super_Weapons(void)
{
	if (GameActive) {
		for (int s = 0; s < SuperWeapon.Count(); s++) {
			if (SuperWeapon[s]->Is_Present() && ((SuperWeapon[s]->NeedsBuilding && !SuperWeapon[s]->Is_One_Time()) || IsDefeated)) {
				bool present = false;
				bool enabled = false;
				if (!IsDefeated) {
					for (int j = 0; j < Buildings.Count(); j++) {
						BuildingClass * b = Buildings[j];
						if (!b->IsInLimbo && b->IsActive && b->House->Fetch_ID() == Fetch_ID()) {
							for (int k = 0; k < 3; k++) {
								BuildingTypeClass const * upgrade = b->Upgrades[k];
								if (upgrade != NULL && (upgrade->SuperWeapon == s || upgrade->SuperWeapon2 == s)) {
									present = true;
									if (!enabled) enabled = b->IsOn;
								}
							}
							if (b->Fetch_Super_Weapon() == s || b->Fetch_Super_Weapon2() == s) {
								present = true;
								if (enabled) break;
								enabled = b->IsOn;
							}
							if (enabled && present) break;
						}
					}
				}

				int power = Power;
				int drain = Drain;
				if (power < drain && drain != 0) {
					if (power == 0 || (double)power / (double)drain < 1.0) {
						enabled = false;
					}
				}

				if (present && !IsDefeated) {
					if (!enabled && SuperWeapon[s]->Is_Powered() && SuperWeapon[s]->SetOnHold(true)) {
						if (Fetch_ID() == PlayerPtr->Fetch_ID()) {
							if (Map.IsTargettingMode == s) {
								Map.IsTargettingMode = SUPER_NONE;
							}
							Map.Column[1].Flag_To_Redraw();
						}
						IsRecalcNeeded = true;
					}

					if (enabled && SuperWeapon[s]->SetOnHold(false)) {
						if (Fetch_ID() == PlayerPtr->Fetch_ID()) {
							if (s == Map.IsTargettingMode) {
								Map.IsTargettingMode = SUPER_NONE;
							}
							Map.Column[1].Flag_To_Redraw();
						}
						IsRecalcNeeded = true;
					}
				} else {
					if (SuperWeapon[s]->Lose() && PlayerPtr != NULL) {
						if (Fetch_ID() == PlayerPtr->Fetch_ID()) {
							if (Map.IsTargettingMode == s) {
								Map.IsTargettingMode = SUPER_NONE;
							}
							Map.Column[1].Flag_To_Redraw();
						}
						IsRecalcNeeded = true;
					}
				}
			}
		}
	}
}

// ---------------------------------------------------------------------------------------------
// NON-EXACT NATIVE DRAFT (lane Y4): HouseClass::Can_Build, unmatched in ra2-decomp. TibSun's text
// (TibSun archive code/house.cpp; SPDX GPL-3.0-or-later, Copyright 2025 Electronic Arts Inc. and
// OpenTS contributors, EA's GPL section 7 terms; THIRD_PARTY.md) with the RA2 twin's YR-era tests
// (src/recovered/house.cpp, RA2 0x004F7870's shape: override prerequisites, stolen technology,
// required and forbidden houses) in place of TibSun's ownable/construction-yard test, marked YR;
// TibSun's GDI/Nod factory groups become YR's refinery group. Behaviour code for the native build
// only; gamemd.exe's version is not compared yet.
// ---------------------------------------------------------------------------------------------
int HouseClass::Can_Build(ObjectTypeClass const * type, bool forced, bool include_in_progress) const
{
	assert(type != NULL);

	if (!forced) {

		TechnoTypeClass const * ttype = (TechnoTypeClass const *)type;
		if (ttype->IsUnbuildable) return(0);

		/*
		**	YR (as the RA2 twin): one owned override prerequisite skips every test below.
		*/
		for (int i = 0; i < ttype->PrerequisiteOverride.Count(); i++) {
			if (ABQuantity.Value(ttype->PrerequisiteOverride[i]) > 0) {
				goto skip;
			}
		}

		/*
		**	An object with a prohibited tech level availability will never be allowed, regardless
		**	of who requests it.
		*/
		if (((TechnoTypeClass const *)type)->Level == -1) return(0);

		TypeList<int> pre = ((TechnoTypeClass const *)type)->Prerequisite;

		int level = Control.TechLevel;
#ifdef _DEBUG
		if (Debug_Cheat) {
			level = 98;
			pre.Clear();
		}
#endif

		/*
		**	YR (as the RA2 twin): stolen technology, and the houses allowed or forbidden to own it
		**	(an alternative owner per kind, from captured factories, also qualifies).
		*/
		if (ttype->RequiresStolenAlliedTech && !Side0TechInfiltrated) return(0);
		if (ttype->RequiresStolenSovietTech && !Side1TechInfiltrated) return(0);
		if (ttype->RequiresStolenThirdTech && !Side2TechInfiltrated) return(0);
		if (ttype->RequiredHouses != (DWORD)-1 && (ttype->RequiredHouses & (1 << Class->House)) == 0) {
			unsigned alt = 0;
			switch ((RTTIType)type->RTTI) {
				case RTTI_INFANTRYTYPE: alt = InfantryAltOwner; break;
				case RTTI_UNITTYPE: alt = UnitAltOwner; break;
				case RTTI_AIRCRAFTTYPE: alt = AircraftAltOwner; break;
				case RTTI_BUILDINGTYPE: alt = BuildingAltOwner; break;
				default: break;
			}
			if ((ttype->RequiredHouses & alt) == 0) return(0);
		}
		if (ttype->ForbiddenHouses != (DWORD)-1 && (ttype->ForbiddenHouses & (1 << Class->House)) != 0) return(0);

		if (((TechnoTypeClass const *)type)->Level > level) return(0);

		/*
		**	The computer can always build everything.
		*/
		if (!Is_Human_Player()) return(1);

		/*
		**	See if the prerequisite requirements have been met.
		*/
		for (int i = 0; i < pre.Count(); i++) {
			switch (pre[i]) {
				case STRUCT_G_POWER: {
					bool found = false;
					for (int j = 0; j < Rule->PrerequisitePower.Count(); j++) {
						if (ABQuantity.Value(Rule->PrerequisitePower[j]) > 0) {
							found = true;
							break;
						}
					}
					if (!found) return(0);
				}
				break;

				case STRUCT_G_FACTORY: {
					bool found = false;
					for (int j = 0; j < Rule->PrerequisiteFactory.Count(); j++) {
						if (ABQuantity.Value(Rule->PrerequisiteFactory[j]) > 0) {
							found = true;
							break;
						}
					}
					if (!found) return(0);
				}
				break;

				case STRUCT_G_BARRACKS: {
					bool found = false;
					for (int j = 0; j < Rule->PrerequisiteBarracks.Count(); j++) {
						if (ABQuantity.Value(Rule->PrerequisiteBarracks[j]) > 0) {
							found = true;
							break;
						}
					}
					if (!found) return(0);
				}
				break;

				case STRUCT_G_RADAR: {
					bool found = false;
					for (int j = 0; j < Rule->PrerequisiteRadar.Count(); j++) {
						if (ABQuantity.Value(Rule->PrerequisiteRadar[j]) > 0) {
							found = true;
							break;
						}
					}
					if (!found) return(0);
				}
				break;

				case STRUCT_G_TECH: {
					bool found = false;
					for (int j = 0; j < Rule->PrerequisiteTech.Count(); j++) {
						if (ABQuantity.Value(Rule->PrerequisiteTech[j]) > 0) {
							found = true;
							break;
						}
					}
					if (!found) return(0);
				}
				break;

				case STRUCT_G_GDIFACTORY: {	// YR: the refinery group (PrerequisiteProc)
					bool found = false;
					for (int j = 0; j < Rule->PrerequisiteProc.Count(); j++) {
						if (ABQuantity.Value(Rule->PrerequisiteProc[j]) > 0) {
							found = true;
							break;
						}
					}
					if (!found) return(0);
				}
				break;

				default: {
					BuildingTypeClass * btype = BuildingTypes[pre[i]];
					if (btype->PowersUpBuilding[0] != '\0') {
						BuildingClass * bptr;
						bool found = false;
						for (int j = Buildings.Count() - 1; j >= 0; j--) {
							bptr = Buildings[j];
							if (!bptr->IsInLimbo && bptr->House == this && bptr->IsOn) {
								if (bptr->Mission != MISSION_DECONSTRUCTION && bptr->MissionQueue != MISSION_DECONSTRUCTION) {
									found = true;
									break;
								}
							}
						}
						if (found) {
							for (int k = 0; k < ARRAY_SIZE(bptr->Upgrades); k++) {
								if (bptr->Upgrades[k] == btype) {
									goto breakout;
								}
							}
						}
						return(0);
					}
					if (ABQuantity.Value(pre[i]) == 0) return(0);
					breakout:;
				}
				break;
			}
		}

	}

skip:
	switch ((RTTIType)type->RTTI) {
		case RTTI_UNITTYPE: {
			UnitTypeClass const * utype = (UnitTypeClass const *)type;
			if (utype->BuildLimit <= 0) {
				return(PUQuantity.Value(type->Fetch_Heap_ID()) < abs(utype->BuildLimit));
			}
			int count = UQuantity.Value(type->Fetch_Heap_ID());
			if (utype->DeploysInto != NULL) {
				count += BQuantity.Value(utype->DeploysInto->Fetch_Heap_ID());
			}
			if (count < utype->BuildLimit) {
				return(1);
			}
			if (include_in_progress) {
				for (int i = 0; i < Factories.Count(); i++) {
					FactoryClass * fptr = Factories[i];
					if (fptr->House == this && fptr->Get_Object() != NULL && fptr->Get_Object()->TClass == type) {
						if (Factories[i] != NULL) {
							return(1);
						}
						break;
					}
				}
			}
			return(-1);
		}
		break;

		case RTTI_INFANTRYTYPE: {
			InfantryTypeClass const * itype = (InfantryTypeClass const *)type;
			if (itype->BuildLimit <= 0) {
				return(PIQuantity.Value(type->Fetch_Heap_ID()) < abs(itype->BuildLimit));
			}
			int count = IQuantity.Value(type->Fetch_Heap_ID());
			if (itype->IsVehicleThief) {
				for (int i = 0; i < Units.Count(); i++) {
					UnitClass * unit = Units[i];
					if (unit->House == this && unit->EnteredByInfType == type->Fetch_Heap_ID()) {
						count++;
					}
				}
			}
			if (itype->BuildLimit <= 0 || count < itype->BuildLimit) {
				return(1);
			}
			if (include_in_progress && count == itype->BuildLimit) {
				for (int i = 0; i < Factories.Count(); i++) {
					FactoryClass * fptr = Factories[i];
					if (fptr->House == this && fptr->Get_Object() != NULL && fptr->Get_Object()->TClass == type) {
						if (Factories[i] != NULL) {
							return(1);
						}
						break;
					}
				}
			}
			return(-1);
		}
		break;

		case RTTI_BUILDINGTYPE: {
			BuildingTypeClass const * btype = (BuildingTypeClass const *)type;
			if (btype->BuildLimit <= 0) {
				return(PBQuantity.Value(type->Fetch_Heap_ID()) < abs(btype->BuildLimit));
			}
			int count = BQuantity.Value(type->Fetch_Heap_ID());
			if (count < btype->BuildLimit) {
				return(1);
			}
			if (include_in_progress) {
				for (int i = 0; i < Factories.Count(); i++) {
					FactoryClass * fptr = Factories[i];
					if (fptr->House == this && fptr->Get_Object() != NULL && fptr->Get_Object()->TClass == type) {
						if (Factories[i] != NULL) {
							return(1);
						}
						break;
					}
				}
			}
			return(-1);
		}
		break;

		case RTTI_AIRCRAFTTYPE: {
			AircraftTypeClass const * atype = (AircraftTypeClass const *)type;
			if (atype->BuildLimit <= 0) {
				return(PAQuantity.Value(type->Fetch_Heap_ID()) < abs(atype->BuildLimit));
			}
			int count = AQuantity.Value(type->Fetch_Heap_ID());
			if (count < atype->BuildLimit) {
				return(1);
			}
			if (include_in_progress) {
				for (int i = 0; i < Factories.Count(); i++) {
					FactoryClass * fptr = Factories[i];
					if (fptr->House == this && fptr->Get_Object() != NULL && fptr->Get_Object()->TClass == type) {
						if (Factories[i] != NULL) {
							return(1);
						}
						break;
					}
				}
			}
			return(-1);
		}
		break;
	}
	return(1);
}

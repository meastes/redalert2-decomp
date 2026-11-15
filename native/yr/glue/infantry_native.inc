
// ---------------------------------------------------------------------------------------------
// NON-EXACT NATIVE DRAFT (lane Y4), appended to the infantry unit: InfantryClass::Assign_Destination
// (AbstractClass *, bool), YR 0x0051AA40 (1,953 bytes, unmatched in ra2-decomp). TibSun's text
// (TibSun archive code/infantry.cpp; SPDX GPL-3.0-or-later, Copyright 2025 Electronic Arts Inc. and
// OpenTS contributors, EA's GPL section 7 terms; THIRD_PARTY.md) with gamemd.exe's changes, read
// from its code and marked YR: the deploy-sequence and same-cell early returns, the rocker link
// release, the transport queue (QueueUpToEnter) and the docking reply, the jump jet's fly test that
// also honours the type's HoverAttack flag (+0x390). Behaviour code for the native build only.
// ---------------------------------------------------------------------------------------------
void InfantryClass::Assign_Destination(AbstractClass * target, bool immediate)
{
	/*
	**	YR: a human player's soldier in one of the deploy sequences (DoType 27-30) keeps it.
	*/
	if (Owner_HouseClass()->Is_Human_Player()) {
		if (Doing == (DoType)27 || Doing == (DoType)28 || Doing == (DoType)29 || Doing == (DoType)30) {
			return;
		}
	}

	/*
	**	YR: a jump jet soldier told to go to the cell it is in ignores the order.
	*/
	if (Class->JumpJet && target != NULL) {
		Cell here = Center_Coord().As_Cell();
		Cell there = target->Center_Coord().As_Cell();
		if (here == there) {
			return;
		}
	}

	/*
	**	YR: break the rocker link with the unit this one was paired with.
	*/
	if (DirectRockerLinkedUnit != NULL) {
		DirectRockerLinkedUnit->DirectRockerLinkedUnit = NULL;
		DirectRockerLinkedUnit = NULL;
	}

	/*
	**	Special flag so that infantry will start heading in the right direction immediately.
	*/
	if (Locomotion->Is_Moving() && target != NULL && Map[Center_Coord()].Is_Clear_To_Move(Class->Speed, true, false)) {
		if (Class->JumpJet || CurrentMission != MISSION_ATTACK || NavCom != target) {
			Stop_Driver();
		}
	}

	/*
	**	When telling an infantry soldier to move to a location twice, then this
	**	means that movement is more important than safety. Get up and run!
	*/
	if (House->Is_Human_Player() && target != NULL && NavCom == target && IsProne && !Class->IsFraidyCat && !Class->IsCyborg) {
		Do_Action(DO_GET_UP);
	}

	/*
	**	Handle entry logic here.
	*/
	if (Get_Mission() == MISSION_ENTER || MissionQueue == MISSION_ENTER) {

		/*
		**	If not already in radio contact (presumed with the transport), then
		**	either try to establish contact if allowed, or just move close and
		**	wait until radio contact can be established.
		*/
		if (!HasAnyLink()) {
			TechnoClass * techno = Dynamic_Cast<TechnoClass *>(target);
			if (techno != NULL) {

				/*
				**	Determine if the transport is already in radio contact. If so, then just move
				**	toward the transport and try to establish contact at a later time.
				*/
				if (techno->HasAnyLink()) {
					if (techno->Fetch_RTTI() == RTTI_UNIT || techno->Fetch_RTTI() == RTTI_BUILDING) {
						/*
						**	YR: queue up to enter the busy transport or building instead of walking to it.
						*/
						QueueUpToEnter = techno;
						ArchiveTarget = NULL;
						target = NULL;
						BASECLASS::Assign_Destination(target, immediate);
						return;
					}
					ArchiveTarget = target;
				} else {
					if (Transmit_Message(RADIO_HELLO, techno) == RADIO_ROGER) {
						RadioMessageType reply = Transmit_Message(RADIO_DOCKING);
						if (reply == RADIO_DOCKING) {
							return;		// YR
						}
						if (reply != RADIO_ROGER) {
							Transmit_Message(RADIO_OVER_OUT);
						}
					}
				}
			}
		} else {
			Path[0] = FACING_NONE;
		}
	} else {
		Path[0] = FACING_NONE;
	}

	if (target != NULL && Class->JumpJet && Locomotion->Is_Moving()) {
		IPersistPtr persist(Locomotion);
		CLSID clsid;
		persist->GetClassID(&clsid);
		if (clsid == CLSID_WalkLocomotion) {
			NavQueue.Add_Head(target);
			target = Get_Target_Cell_Ptr();
			if (target != NULL && ((CellClass *)target)->IsUnderBridge) {
				target = NULL;
			}
		}
	}

	if (Class->JumpJet && target != NULL && !Locomotion->Is_Moving()) {
		bool should_fly = Should_JumpJet_Fly(Destination_Coord().As_Cell(), target->Center_Coord().As_Cell());
		bool jumpjet = Is_JumpJet();
		if (Class->HoverAttack) {
			should_fly = true;		// YR: the type's flag at +0x390 always flies
		}
		if (jumpjet) {
			if (!should_fly) {
				IPiggybackPtr piggy(Locomotion);
				if (piggy != NULL) {
					if (piggy->Is_Piggybacking() && piggy->Is_Ok_To_End()) {
						piggy->End_Piggyback(&Locomotion);
					}
				}
				ILocomotionPtr walk(CLSID_WalkLocomotion);
				walk->Link_To_Object(this);
				piggy = IPiggybackPtr(walk);
				if (piggy != NULL) {
					piggy->Begin_Piggyback(Locomotion);
					Locomotion = walk;
				}
			}
		} else {
			if (should_fly) {
				IPiggybackPtr piggy(Locomotion);
				if (piggy != NULL) {
					if (piggy->Is_Piggybacking() && piggy->Is_Ok_To_End()) {
						piggy->End_Piggyback(&Locomotion);
					}
				}
			}
		}
	}

	BASECLASS::Assign_Destination(target, immediate);
}

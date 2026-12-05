//----------------------------------------------------
//
// GPL code license:
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation; either version 2 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program; if not, write to the Free Software
// Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
//
//---------------------------------------------------
//
// VC:MP Multiplayer Modification For GTA:VC
// Copyright 2004-2005 SA:MP Team
//
// File Author: kyeman
//
//----------------------------------------------------

#include "../netgame.h"
#include "../player.h"

extern CNetGame *pNetGame;
extern CConfig *pServerConfig;

//----------------------------------------------------
// RETURNS NUMBER OF SPAWNS

int CGameModeGeneric::Init()
{
	// Load up all the spawns.
	int iSpawnConfigCount = pServerConfig->GetConfigArrayCount("CLASS");
	int x=1;
	char * szSpawnConf;

	while(x<=iSpawnConfigCount) {
		szSpawnConf = pServerConfig->GetConfigEntryAsString("CLASS",x);
		if (szSpawnConf != NULL) {
			unsigned int team = 0;
			unsigned int skin = 0;
			auto& spawn = m_AvailableSpawns[x - 1];
			const int parsedFields = sscanf(szSpawnConf, "%u%u%f%f%f%f%d%d%d%d%d%d",
				&team,
				&skin,
				&spawn.vecPos.X,
				&spawn.vecPos.Y,
				&spawn.vecPos.Z,
				&spawn.fRotation,
				&spawn.iSpawnWeapons[0],
				&spawn.iSpawnWeaponsAmmo[0],
				&spawn.iSpawnWeapons[1],
				&spawn.iSpawnWeaponsAmmo[1],
				&spawn.iSpawnWeapons[2],
				&spawn.iSpawnWeaponsAmmo[2]);

			if (parsedFields == 12 && team <= 255 && skin <= 255) {
				spawn.byteTeam = static_cast<BYTE>(team);
				spawn.byteSkin = static_cast<BYTE>(skin);
			}
		}
		x++;
	}

	return iSpawnConfigCount;
}

//----------------------------------------------------

void CGameModeGeneric::HandleClientJoin(BYTE bytePlayerID) 
{
	

}

//----------------------------------------------------

BOOL CGameModeGeneric::HandleSpawnClassRequest(BYTE bytePlayerID,
											   int iSpawnType)
{
	CPlayer *pPlayer;
	pPlayer = pNetGame->GetPlayerPool()->GetAt(bytePlayerID);

	if(pPlayer && (iSpawnType <= (pNetGame->m_iSpawnsAvailable - 1))) {

		pPlayer->SetSpawnInfo(
			m_AvailableSpawns[iSpawnType].byteTeam,
			m_AvailableSpawns[iSpawnType].byteSkin,
			&m_AvailableSpawns[iSpawnType].vecPos,
			m_AvailableSpawns[iSpawnType].fRotation,
			m_AvailableSpawns[iSpawnType].iSpawnWeapons[0],
			m_AvailableSpawns[iSpawnType].iSpawnWeaponsAmmo[0],
			m_AvailableSpawns[iSpawnType].iSpawnWeapons[1],
			m_AvailableSpawns[iSpawnType].iSpawnWeaponsAmmo[1],
			m_AvailableSpawns[iSpawnType].iSpawnWeapons[2],
			m_AvailableSpawns[iSpawnType].iSpawnWeaponsAmmo[2]
			);

		return TRUE;
	}
 
	return FALSE;
}

//----------------------------------------------------
// EOF
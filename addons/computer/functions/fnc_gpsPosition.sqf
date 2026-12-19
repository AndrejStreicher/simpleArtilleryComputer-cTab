#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Fills own position from a GPS, ACE MicroDAGR or cTab device.
 * Checks both assigned slots (GPS slot) and uniform/vest/backpack.
 */

private _gpsDevices = ["ItemGPS", "ACE_microDAGR", "ItemcTab", "ItemAndroid", "ItemMicroDAGR"];
// ace_common_fnc_uniqueItems only covers container cargo, so add assigned slot items too
private _playerItems = (assignedItems ace_player) + (ace_player call ace_common_fnc_uniqueItems);

if (_gpsDevices findAny _playerItems == -1) exitWith {
    [LLSTRING(noGPS), STATUS_ERROR] call FUNC(setStatus);
};

([getPosATL ace_player] call ace_common_fnc_getMapGridFromPos) params ["_easting", "_northing"];
private _display = findDisplay IDC_ARTILLERYCOMPUTER;
(_display displayCtrl IDC_OWNGRID_X) ctrlSetText _easting;
(_display displayCtrl IDC_OWNGRID_Y) ctrlSetText _northing;
[LLSTRING(gpsUpdated), STATUS_OK] call FUNC(setStatus);

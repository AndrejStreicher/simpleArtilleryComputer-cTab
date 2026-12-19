#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Gets own position if GPS/MicroDagr/cTab device present in equipment.
 * Checks both assigned slots (e.g. GPS slot) and uniform/vest/backpack.
*/

private _gpsDevices = ["ItemGPS", "ACE_microDAGR", "ItemcTab", "ItemAndroid", "ItemMicroDAGR"];
// ace_common_fnc_uniqueItems only covers container cargo, so add assigned slot items too
private _playerItems = (assignedItems ace_player) + (ace_player call ace_common_fnc_uniqueItems);

if (_gpsDevices findAny _playerItems != -1) then {
  private _pos = [getPos ace_player] call ace_common_fnc_getMapGridFromPos;
  private _easting = _pos #0;
  private _northing = _pos #1;
  private _display = findDisplay IDC_ARTILLERYCOMPUTER;
  private _xOwn = _display displayCtrl IDC_OWNGRID_X;
  private _yOwn = _display displayCtrl IDC_OWNGRID_Y;
  _xOwn ctrlSetText _easting;
  _yOwn ctrlSetText _northing;
} else {
  systemChat LLSTRING(noGPS);
};

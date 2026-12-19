#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Fills the dialog: nearby guns and charges, saved inputs and results.
 */

params ["_display"];
uiNamespace setVariable [QGVAR(display), _display];
private _ctrlChargeList = _display displayCtrl IDC_CHARGE_LIST;

private _data = missionNamespace getVariable [QGVAR(computerData), ["", "", "", "", "", "", "", 0, "", 1, 4]];
_data params ["_xOwn", "_yOwn", "_xTarget", "_yTarget", "_dir", "_dis", "_elev", "_charge", "_tof", "_angle", "_grid"];

private _vehicles = nearestObjects [ace_player, ["LandVehicle"], SCAN_RADIUS];
private _gunNames = [_vehicles] call FUNC(scanWeapons);
{
    _x params ["", "", "", "", "", "", ["_name", ""], ["_tooltip", ""]];
    _ctrlChargeList lbAdd _name;
    _ctrlChargeList lbSetTooltip [_forEachIndex, _tooltip];
} forEach GVAR(magModeData);

(_display displayCtrl IDC_OWNGRID_X) ctrlSetText _xOwn;
(_display displayCtrl IDC_OWNGRID_Y) ctrlSetText _yOwn;
(_display displayCtrl IDC_TARGETGRID_X) ctrlSetText _xTarget;
(_display displayCtrl IDC_TARGETGRID_Y) ctrlSetText _yTarget;
(_display displayCtrl IDC_TARGETDIR) ctrlSetText _dir;
(_display displayCtrl IDC_TARGETDIST) ctrlSetText _dis;
(_display displayCtrl IDC_TARGETELEV) ctrlSetText _elev;
(_display displayCtrl IDC_TARGETTOF) ctrlSetText _tof;
(_display displayCtrl IDC_ANGLE) lbSetCurSel _angle;
(_display displayCtrl IDC_GRID) lbSetCurSel _grid;

private _ctrlGun = _display displayCtrl IDC_GUN_NAME;
if (GVAR(magModeData) isEqualTo []) then {
    _ctrlGun ctrlSetText LLSTRING(noArtillery);
    [LLSTRING(noArtillery), STATUS_ERROR] call FUNC(setStatus);
} else {
    _ctrlGun ctrlSetText (_gunNames joinString ", ");
    // Saved charge may belong to a different gun with a shorter list
    if (_charge < 0 || {_charge >= lbSize _ctrlChargeList}) then {_charge = 0};
    _ctrlChargeList lbSetCurSel _charge;
    [LLSTRING(ready), STATUS_INFO] call FUNC(setStatus);
};

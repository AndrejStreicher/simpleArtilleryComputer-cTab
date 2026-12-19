#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Saves dialog inputs and results. Stored per client, so they survive respawn.
 */

params ["_display"];

GVAR(computerData) = [
    ctrlText (_display displayCtrl IDC_OWNGRID_X),
    ctrlText (_display displayCtrl IDC_OWNGRID_Y),
    ctrlText (_display displayCtrl IDC_TARGETGRID_X),
    ctrlText (_display displayCtrl IDC_TARGETGRID_Y),
    ctrlText (_display displayCtrl IDC_TARGETDIR),
    ctrlText (_display displayCtrl IDC_TARGETDIST),
    ctrlText (_display displayCtrl IDC_TARGETELEV),
    lbCurSel (_display displayCtrl IDC_CHARGE_LIST),
    ctrlText (_display displayCtrl IDC_TARGETTOF),
    lbCurSel (_display displayCtrl IDC_ANGLE),
    lbCurSel (_display displayCtrl IDC_GRID)
];

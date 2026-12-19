#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Shows a message in the computer's status bar.
 *
 * Arguments:
 * 0: Message <STRING>
 * 1: Type - STATUS_INFO, STATUS_OK or STATUS_ERROR <NUMBER> (default: STATUS_INFO)
 */

params ["_message", ["_type", STATUS_INFO]];

// findDisplay does not see the dialog yet during onLoad, so use the display stored by FUNC(onDialogLoad)
private _ctrl = (uiNamespace getVariable [QGVAR(display), displayNull]) displayCtrl IDC_STATUS;
if (isNull _ctrl) exitWith {systemChat _message};

private _color = [
    [0.75, 0.82, 0.70, 1],
    [0.45, 0.90, 0.40, 1],
    [1.00, 0.40, 0.30, 1]
] select (_type max 0 min 2);

_ctrl ctrlSetText _message;
_ctrl ctrlSetTextColor _color;

#include "script_component.hpp"
#include "\a3\ui_f\hpp\defineDIKCodes.inc"

if !(hasInterface) exitWith {};

[LLSTRING(computer), QGVAR(openComputer), LLSTRING(Action_OpenComputer), {
    if (dialog || {!isNull (findDisplay IDC_ARTILLERYCOMPUTER)}) exitWith {};
    if !(call FUNC(canUseComputer)) exitWith {};
    call FUNC(createDialog);
    true
}, {}, [DIK_P, [false, false, false]]] call CBA_fnc_addKeybind;

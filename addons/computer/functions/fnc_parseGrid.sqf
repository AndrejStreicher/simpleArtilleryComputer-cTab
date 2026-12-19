#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Validates a grid reference and converts it to a map position.
 * Easting and northing must each be 3-5 digits and of equal length.
 *
 * Arguments:
 * 0: Easting <STRING>
 * 1: Northing <STRING>
 * 2: Keypad 1-9 inside the grid square, 0 = centre <NUMBER> (default: 0)
 *
 * Return Value:
 * Position [x, y, 0], or [] if the grid is invalid <ARRAY>
 */

params ["_easting", "_northing", ["_keypad", 0]];

private _digits = toArray "0123456789";
private _fnc_isValid = {
    private _chars = toArray _this;
    (count _chars) in [3, 4, 5] && {_chars findIf {!(_x in _digits)} == -1}
};

if !(_easting call _fnc_isValid && {_northing call _fnc_isValid} && {count _easting == count _northing}) exitWith {[]};

private _grid = _easting + _northing;
private _corner = [_grid, false] call ace_common_fnc_getMapPosFromGrid;
private _center = [_grid, true] call ace_common_fnc_getMapPosFromGrid;

if (_keypad < 1 || {_keypad > 9}) exitWith {_center};

// Keypad layout (7 8 9 / 4 5 6 / 1 2 3): split the square into thirds, aim at the middle of a third
private _col = (_keypad - 1) % 3;
private _row = floor ((_keypad - 1) / 3);
private _cellX = 2 * ((_center select 0) - (_corner select 0));
private _cellY = 2 * ((_center select 1) - (_corner select 1));

[
    (_corner select 0) + _cellX * (2 * _col + 1) / 6,
    (_corner select 1) + _cellY * (2 * _row + 1) / 6,
    0
]

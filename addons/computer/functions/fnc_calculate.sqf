#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Calculates the firing solution and shows it in the dialog.
 * Uses a vacuum trajectory, or ACE's drag simulation when
 * ace_artillerytables_advancedCorrections is enabled.
 */

private _display = findDisplay IDC_ARTILLERYCOMPUTER;
private _ctrlChargeList = _display displayCtrl IDC_CHARGE_LIST;
private _ctrlAngle = _display displayCtrl IDC_ANGLE;
private _ctrlGrid = _display displayCtrl IDC_GRID;

private _fnc_fail = {
    {(_display displayCtrl _x) ctrlSetText "-"} forEach [IDC_TARGETDIR, IDC_TARGETDIST, IDC_TARGETELEV, IDC_TARGETTOF];
    [_this, STATUS_ERROR] call FUNC(setStatus);
};

if (GVAR(magModeData) isEqualTo []) exitWith {LLSTRING(noArtillery) call _fnc_fail};
private _chargeIndex = lbCurSel _ctrlChargeList;
if (_chargeIndex < 0 || {_chargeIndex >= count GVAR(magModeData)}) exitWith {LLSTRING(noChargeSelected) call _fnc_fail};

(GVAR(magModeData) select _chargeIndex) params ["_muzzleVelocity", "_minElev", "_maxElev", "_minRange", "_maxRange", ["_airFriction", 0]];

private _posOwn = [
    ctrlText (_display displayCtrl IDC_OWNGRID_X),
    ctrlText (_display displayCtrl IDC_OWNGRID_Y)
] call FUNC(parseGrid);
if (_posOwn isEqualTo []) exitWith {LLSTRING(wrongOwnGrid) call _fnc_fail};

private _posTarget = [
    ctrlText (_display displayCtrl IDC_TARGETGRID_X),
    ctrlText (_display displayCtrl IDC_TARGETGRID_Y),
    _ctrlGrid lbValue (lbCurSel _ctrlGrid)
] call FUNC(parseGrid);
if (_posTarget isEqualTo []) exitWith {LLSTRING(wrongTargetGrid) call _fnc_fail};

private _distance = _posOwn distance2D _posTarget;
if (_distance < 1 || {_distance > _maxRange} || {_distance < _minRange}) exitWith {LLSTRING(wrongDistance) call _fnc_fail};

private _zOwn = getTerrainHeightASL _posOwn;
private _heightDiff = (getTerrainHeightASL _posTarget) - _zOwn;
private _azimuth = (round ((_posOwn getDir _posTarget) * DEGTOMILS)) % MILS_FULL_CIRCLE;
private _highAngle = (_ctrlAngle lbValue (lbCurSel _ctrlAngle)) > 0;

private _useAceDrag = (missionNamespace getVariable ["ace_artillerytables_advancedCorrections", false])
    && {_airFriction < 0}
    && {!isNil "ace_artillerytables_fnc_calculateElevation"}
    && {!isNil "ace_weather_fnc_calculateAirDensity"};

private _reachable = true;
private _elevDeg = 0;
private _tof = 0;

if (_useAceDrag) then {
    // Same atmosphere model as ace_artillerytables_fnc_firedEH; wind is not known to the computer
    private _temperature = _zOwn call ace_weather_fnc_calculateTemperatureAtHeight;
    private _pressure = _zOwn call ace_weather_fnc_calculateBarometricPressure;
    private _humidity = missionNamespace getVariable ["ace_weather_currentHumidity", 0];
    private _airDensity = [_temperature, _pressure, _humidity] call ace_weather_fnc_calculateAirDensity;

    ([_distance, _heightDiff, _muzzleVelocity, _highAngle, _airFriction, _temperature, _airDensity, 0, 0] call ace_artillerytables_fnc_calculateElevation) params ["_elevMils", "", "_tofSim"];
    if (_elevMils < 0) then {
        _reachable = false;
    } else {
        _elevDeg = _elevMils / DEGTOMILS;
        _tof = _tofSim;
    };
} else {
    // Vacuum trajectory: tan(theta) = (v^2 +/- sqrt(v^4 - g(g*d^2 + 2*h*v^2))) / (g*d)
    private _discriminant = _muzzleVelocity^4 - GRAVITY * (GRAVITY * _distance^2 + 2 * _heightDiff * _muzzleVelocity^2);
    if (_discriminant < 0) then {
        _reachable = false;
    } else {
        private _sign = [-1, 1] select _highAngle;
        _elevDeg = atan ((_muzzleVelocity^2 + _sign * sqrt _discriminant) / (GRAVITY * _distance));
        _tof = _distance / (_muzzleVelocity * cos _elevDeg);
    };
};

if (!_reachable) exitWith {LLSTRING(unreachable) call _fnc_fail};
if (_elevDeg > _maxElev || {_elevDeg < _minElev}) exitWith {LLSTRING(wrongElevation) call _fnc_fail};

(_display displayCtrl IDC_TARGETDIR) ctrlSetText str _azimuth;
(_display displayCtrl IDC_TARGETDIST) ctrlSetText str round _distance;
(_display displayCtrl IDC_TARGETELEV) ctrlSetText str round (_elevDeg * DEGTOMILS);
(_display displayCtrl IDC_TARGETTOF) ctrlSetText str round _tof;

[[LLSTRING(solutionReady), LLSTRING(solutionReadyDrag)] select _useAceDrag, STATUS_OK] call FUNC(setStatus);

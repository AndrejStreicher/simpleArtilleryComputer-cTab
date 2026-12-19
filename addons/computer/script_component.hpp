#define COMPONENT computer
#define COMPONENT_BEAUTIFIED Computer
#include "\z\krzycac\addons\main\script_mod.hpp"
#include "\z\krzycac\addons\main\script_macros.hpp"

#include "\a3\ui_f\hpp\defineCommonGrids.inc"

#define GRAVITY 9.8066
#define SINALPHAMIN 0.12
#define DEGTOMILS 17.77778
#define MILS_FULL_CIRCLE 6400
#define SCAN_RADIUS 25

// ACE artillerytables default for magazines without ace_artillerytables_airFriction
#define ACE_DEFAULT_AIR_FRICTION -0.00006

#define IDC_ARTILLERYCOMPUTER 47500
#define IDC_OWNGRID_X 47501
#define IDC_OWNGRID_Y 47502
#define IDC_TARGETGRID_X 47503
#define IDC_TARGETGRID_Y 47504
#define IDC_TARGETDIR 47505
#define IDC_TARGETDIST 47506
#define IDC_TARGETELEV 47507
#define IDC_TARGETTOF 47508
#define IDC_CHARGE_LIST 47509
#define IDC_BUTTON_APPLY 47510
#define IDC_BUTTON_CONNECT 47511
#define IDC_ANGLE 47512
#define IDC_GRID 47513
#define IDC_STATUS 47514
#define IDC_GUN_NAME 47515

// Status message types for FUNC(setStatus)
#define STATUS_INFO 0
#define STATUS_OK 1
#define STATUS_ERROR 2

#include "\a3\ui_f\hpp\defineResincl.inc"

// Grid helpers (GUI_GRID: 40 x 25 units, centred). The tablet screen spans roughly x 3.2-37, y -1.6-24.4.
#define GX(N) QUOTE(N * GUI_GRID_W + GUI_GRID_CENTER_X)
#define GY(N) QUOTE(N * GUI_GRID_H + GUI_GRID_CENTER_Y)
#define GW(N) QUOTE(N * GUI_GRID_W)
#define GH(N) QUOTE(N * GUI_GRID_H)
#define POS(X,Y,W,H) x = GX(X); y = GY(Y); w = GW(W); h = GH(H)

// Palette
#define COLOR_SCREEN {0.05, 0.07, 0.05, 1}
#define COLOR_PANEL {0.10, 0.13, 0.10, 1}
#define COLOR_INPUT {0.02, 0.03, 0.02, 1}
#define COLOR_ACCENT {0.90, 0.68, 0.15, 1}
#define COLOR_ACCENT_HOVER {1.00, 0.80, 0.30, 1}
#define COLOR_TEXT {0.82, 0.90, 0.78, 1}
#define COLOR_TEXT_DIM {0.52, 0.62, 0.48, 1}
#define COLOR_TEXT_DARK {0.05, 0.06, 0.04, 1}
#define COLOR_NONE {0, 0, 0, 0}

#define TOOLTIP_COLORS \
    tooltipColorText[] = COLOR_TEXT; \
    tooltipColorBox[] = COLOR_ACCENT; \
    tooltipColorShade[] = COLOR_PANEL

class RscButton;
class RscEdit;
class RscListBox;
class RscText;
class RscToolbox;

// Base styles
class GVAR(RscPanel): RscText {
    text = "";
    colorBackground[] = COLOR_PANEL;
};

class GVAR(RscLabel): RscText {
    shadow = 0;
    font = "PuristaMedium";
    sizeEx = GH(0.9);
    colorText[] = COLOR_TEXT_DIM;
    colorBackground[] = COLOR_NONE;
    TOOLTIP_COLORS;
};

class GVAR(RscTitle): GVAR(RscLabel) {
    font = "PuristaBold";
    sizeEx = GH(0.95);
    colorText[] = COLOR_ACCENT;
};

class GVAR(RscValue): GVAR(RscLabel) {
    style = ST_RIGHT;
    font = "EtelkaMonospaceProBold";
    sizeEx = GH(1.7);
    colorText[] = COLOR_TEXT;
};

class GVAR(RscEdit): RscEdit {
    shadow = 0;
    style = ST_CENTER;
    font = "EtelkaMonospacePro";
    sizeEx = GH(1.15);
    maxChars = 5;
    colorText[] = COLOR_TEXT;
    colorBackground[] = COLOR_INPUT;
    colorSelection[] = COLOR_ACCENT;
    colorDisabled[] = COLOR_TEXT_DIM;
    TOOLTIP_COLORS;
};

class GVAR(RscButton): RscButton {
    // No shadow: the default dark shadow smears dark text on the amber background
    shadow = 0;
    font = "PuristaSemibold";
    sizeEx = GH(1);
    colorText[] = COLOR_TEXT_DARK;
    colorDisabled[] = COLOR_TEXT_DIM;
    colorBackground[] = COLOR_ACCENT;
    colorBackgroundActive[] = COLOR_ACCENT_HOVER;
    colorBackgroundDisabled[] = COLOR_PANEL;
    colorFocused[] = COLOR_ACCENT;
    colorShadow[] = COLOR_NONE;
    colorBorder[] = COLOR_NONE;
    offsetPressedX = 0;
    offsetPressedY = 0;
    TOOLTIP_COLORS;
};

class GVAR(RscToolbox): RscToolbox {
    shadow = 0;
    font = "PuristaSemibold";
    sizeEx = GH(1);
    colorText[] = COLOR_TEXT;
    colorTextSelect[] = COLOR_TEXT_DARK;
    colorTextDisable[] = COLOR_TEXT_DIM;
    colorBackground[] = COLOR_INPUT;
    colorSelectedBg[] = COLOR_ACCENT;
    colorDisable[] = COLOR_TEXT_DIM;
    TOOLTIP_COLORS;
};

class GVAR(artilleryComputer) {
    idd = IDC_ARTILLERYCOMPUTER;
    name = QGVAR(artilleryComputer);

    enableSimulation = 1;
    movingEnable = 0;

    onLoad = QUOTE(_this call FUNC(onDialogLoad));
    onUnload = QUOTE(_this call FUNC(onDialogUnload));

    class Objects {
        class GVAR(backgroundTablet) {
            idc = -1;
            type = 82;
            model = QUOTE(\A3\Props_F_Exp_A\Military\Equipment\Tablet_02_F.p3d);

            direction[] = {0,-1,0};
            up[] = {0,1,-1};

            x = 0.5;
            y = 0.5;
            z = 0.2;

            xBack = 0.5;
            yBack = 0.5;
            zBack = 0.2;

            inBack = 0;

            scale = 1;
            enableZoom = 0;
            zoomDuration = 0.001;
            onLoad = QUOTE((_this select 0) ctrlEnable false);
        };
    };

    class controls {
        // Screen and header
        class GVAR(screen): GVAR(RscPanel) {
            POS(3.4,-1.4,33.4,25.6);
            colorBackground[] = COLOR_SCREEN;
        };
        class GVAR(headerBar): GVAR(RscPanel) {
            POS(3.4,-1.4,33.4,1.8);
        };
        class GVAR(headerAccent): GVAR(RscPanel) {
            POS(3.4,0.4,33.4,0.1);
            colorBackground[] = COLOR_ACCENT;
        };
        class GVAR(headerTitle): GVAR(RscTitle) {
            POS(3.8,-1.3,15,1.6);
            sizeEx = GH(1.1);
            text = CSTRING(computer);
        };
        class GVAR(gunName): GVAR(RscLabel) {
            idc = IDC_GUN_NAME;
            POS(18.8,-1.3,16.6,1.6);
            style = ST_RIGHT;
            colorText[] = COLOR_TEXT;
            text = "";
            tooltip = CSTRING(artilleryComputer_gunName_tooltip);
        };
        class GVAR(headerClose): GVAR(RscButton) {
            POS(35.5,-1.2,1.1,1.4);
            text = "X";
            colorText[] = COLOR_TEXT;
            colorBackground[] = COLOR_NONE;
            colorFocused[] = COLOR_NONE;
            colorBackgroundActive[] = {0.6, 0.15, 0.1, 1};
            tooltip = CSTRING(artilleryComputer_closeButtonTooltip);
            onButtonClick = QUOTE((ctrlParent (_this select 0)) closeDisplay 0);
        };

        // Left column: trajectory and charge
        class GVAR(angleText): GVAR(RscTitle) {
            POS(3.8,1.0,13,1.2);
            text = CSTRING(artilleryComputer_trajectory);
        };
        class GVAR(angle): GVAR(RscToolbox) {
            idc = IDC_ANGLE;
            POS(3.8,2.2,13,1.5);
            rows = 1;
            columns = 2;
            strings[] = {CSTRING(artilleryComputer_low), CSTRING(artilleryComputer_high)};
            checked_strings[] = {CSTRING(artilleryComputer_low), CSTRING(artilleryComputer_high)};
            values[] = {-1, 1};
            onToolBoxSelChanged = QUOTE(playSound 'click');
        };
        class GVAR(chargeText): GVAR(RscTitle) {
            POS(3.8,4.3,13,1.2);
            text = CSTRING(artilleryComputer_charge);
        };
        class GVAR(charge): RscListBox {
            idc = IDC_CHARGE_LIST;
            POS(3.8,5.5,13,15.5);
            shadow = 0;
            font = "PuristaMedium";
            sizeEx = GH(0.85);
            rowHeight = GH(1.2);
            colorText[] = COLOR_TEXT;
            colorBackground[] = COLOR_INPUT;
            colorSelect[] = COLOR_TEXT_DARK;
            colorSelect2[] = COLOR_TEXT_DARK;
            colorSelectBackground[] = COLOR_ACCENT;
            colorSelectBackground2[] = COLOR_ACCENT;
            TOOLTIP_COLORS;
            onLBSelChanged = QUOTE(playSound 'click');
        };

        // Own position panel
        class GVAR(ownPanel): GVAR(RscPanel) {
            POS(17.6,1.0,9.1,6.6);
        };
        class GVAR(ownGrid): GVAR(RscTitle) {
            POS(17.8,1.1,8.8,1.3);
            text = CSTRING(artilleryComputer_ownGrid);
            tooltip = CSTRING(artilleryComputer_ownGrid_tooltip);
        };
        class GVAR(connectToGps): GVAR(RscButton) {
            idc = IDC_BUTTON_CONNECT;
            POS(17.8,6.6,8.7,1.0);
            sizeEx = GH(0.85);
            text = CSTRING(artilleryComputer_useGps);
            tooltip = CSTRING(artilleryComputer_buttonConnect_tooltip);
            onButtonClick = QUOTE(playSound 'click'; call FUNC(gpsPosition));
        };
        class GVAR(ownGridX): GVAR(RscLabel) {
            POS(17.9,3.0,1.4,1.5);
            text = "X";
            colorText[] = COLOR_TEXT;
            tooltip = CSTRING(artilleryComputer_ownGridX_tooltip);
        };
        class GVAR(editOwnGridX): GVAR(RscEdit) {
            idc = IDC_OWNGRID_X;
            POS(19.4,3.0,7,1.5);
            tooltip = CSTRING(artilleryComputer_ownGridX_tooltip);
        };
        class GVAR(ownGridY): GVAR(ownGridX) {
            POS(17.9,4.9,1.4,1.5);
            text = "Y";
            tooltip = CSTRING(artilleryComputer_ownGridY_tooltip);
        };
        class GVAR(editOwnGridY): GVAR(RscEdit) {
            idc = IDC_OWNGRID_Y;
            POS(19.4,4.9,7,1.5);
            tooltip = CSTRING(artilleryComputer_ownGridY_tooltip);
        };
        // Target position panel
        class GVAR(targetPanel): GVAR(ownPanel) {
            POS(27.3,1.0,9.1,6.6);
        };
        class GVAR(targetGrid): GVAR(RscTitle) {
            POS(27.5,1.1,8.8,1.3);
            text = CSTRING(artilleryComputer_targetGrid);
            tooltip = CSTRING(artilleryComputer_targetGrid_tooltip);
        };
        class GVAR(targetGridX): GVAR(ownGridX) {
            POS(27.6,3.0,1.4,1.5);
            tooltip = CSTRING(artilleryComputer_targetGridX_tooltip);
        };
        class GVAR(editTargetGridX): GVAR(RscEdit) {
            idc = IDC_TARGETGRID_X;
            POS(29.1,3.0,7,1.5);
            tooltip = CSTRING(artilleryComputer_targetGridX_tooltip);
        };
        class GVAR(targetGridY): GVAR(ownGridX) {
            POS(27.6,4.9,1.4,1.5);
            text = "Y";
            tooltip = CSTRING(artilleryComputer_targetGridY_tooltip);
        };
        class GVAR(editTargetGridY): GVAR(RscEdit) {
            idc = IDC_TARGETGRID_Y;
            POS(29.1,4.9,7,1.5);
            tooltip = CSTRING(artilleryComputer_targetGridY_tooltip);
        };
        class GVAR(targetHint): GVAR(RscLabel) {
            POS(27.5,6.4,8.8,1);
            sizeEx = GH(0.75);
            text = CSTRING(artilleryComputer_gridHint);
        };

        // Firing solution panel
        class GVAR(solutionPanel): GVAR(RscPanel) {
            POS(17.6,8.2,9.1,12.8);
        };
        class GVAR(solutionTitle): GVAR(RscTitle) {
            POS(17.8,8.3,8.8,1.3);
            text = CSTRING(artilleryComputer_solution);
        };

        class GVAR(targetDir): GVAR(RscLabel) {
            POS(17.9,10.0,2.6,2.3);
            text = "DIR";
            tooltip = CSTRING(artilleryComputer_targetDir_tooltip);
        };
        class GVAR(valueTargetDir): GVAR(RscValue) {
            idc = IDC_TARGETDIR;
            POS(20.3,10.0,4.4,2.3);
            tooltip = CSTRING(artilleryComputer_targetDir_tooltip);
        };
        class GVAR(unitTargetDir): GVAR(RscLabel) {
            POS(24.7,10.0,1.9,2.3);
            sizeEx = GH(0.8);
            text = "mil";
        };

        class GVAR(targetElev): GVAR(targetDir) {
            POS(17.9,12.7,2.6,2.3);
            text = "ELEV";
            tooltip = CSTRING(artilleryComputer_targetElev_tooltip);
        };
        class GVAR(valueTargetElev): GVAR(RscValue) {
            idc = IDC_TARGETELEV;
            POS(20.3,12.7,4.4,2.3);
            colorText[] = COLOR_ACCENT;
            tooltip = CSTRING(artilleryComputer_targetElev_tooltip);
        };
        class GVAR(unitTargetElev): GVAR(unitTargetDir) {
            POS(24.7,12.7,1.9,2.3);
        };

        class GVAR(targetDist): GVAR(targetDir) {
            POS(17.9,15.4,2.6,2.3);
            text = "DIS";
            tooltip = CSTRING(artilleryComputer_targetDist_tooltip);
        };
        class GVAR(valueTargetDist): GVAR(RscValue) {
            idc = IDC_TARGETDIST;
            POS(20.3,15.4,4.4,2.3);
            tooltip = CSTRING(artilleryComputer_targetDist_tooltip);
        };
        class GVAR(unitTargetDist): GVAR(unitTargetDir) {
            POS(24.7,15.4,1.9,2.3);
            text = "m";
        };

        class GVAR(targetTOF): GVAR(targetDir) {
            POS(17.9,18.1,2.6,2.3);
            text = "TOF";
            tooltip = CSTRING(artilleryComputer_targetTOF_tooltip);
        };
        class GVAR(valueTargetTOF): GVAR(RscValue) {
            idc = IDC_TARGETTOF;
            POS(20.3,18.1,4.4,2.3);
            tooltip = CSTRING(artilleryComputer_targetTOF_tooltip);
        };
        class GVAR(unitTargetTOF): GVAR(unitTargetDir) {
            POS(24.7,18.1,1.9,2.3);
            text = "s";
        };

        // Keypad and calculate
        class GVAR(keypadPanel): GVAR(RscPanel) {
            POS(27.3,8.2,9.1,9.0);
        };
        class GVAR(keypadTitle): GVAR(RscTitle) {
            POS(27.5,8.3,8.8,1.3);
            text = CSTRING(artilleryComputer_keypad);
            tooltip = CSTRING(artilleryComputer_keypad_tooltip);
        };
        class GVAR(grid): GVAR(RscToolbox) {
            idc = IDC_GRID;
            POS(27.7,9.8,8.3,7.0);
            rows = 3;
            columns = 3;
            sizeEx = GH(1.2);
            strings[] = {"7", "8", "9", "4", "5", "6", "1", "2", "3"};
            values[] = {7, 8, 9, 4, 5, 6, 1, 2, 3};
            tooltip = CSTRING(artilleryComputer_keypad_tooltip);
            onToolBoxSelChanged = QUOTE(playSound 'click');
        };
        class GVAR(buttonApply): GVAR(RscButton) {
            idc = IDC_BUTTON_APPLY;
            POS(27.3,17.8,9.1,3.2);
            sizeEx = GH(1.3);
            text = CSTRING(artilleryComputer_buttonApply);
            tooltip = CSTRING(artilleryComputer_buttonApply_tooltip);
            onButtonClick = QUOTE(playSound 'click'; call FUNC(calculate));
        };

        // Status bar
        class GVAR(statusPanel): GVAR(RscPanel) {
            POS(3.8,21.6,32.6,1.6);
        };
        class GVAR(status): GVAR(RscLabel) {
            idc = IDC_STATUS;
            POS(4.0,21.6,32.2,1.6);
            colorText[] = COLOR_TEXT;
            text = "";
        };

        // Invisible button over the tablet's bezel power button
        class GVAR(buttonClose): RscButton {
            POS(19.5,27.7,1,1);
            text = "";
            colorBackground[] = COLOR_NONE;
            colorBackgroundActive[] = COLOR_NONE;
            colorFocused[] = COLOR_NONE;
            colorShadow[] = COLOR_NONE;
            colorBorder[] = COLOR_NONE;
            tooltip = CSTRING(artilleryComputer_closeButtonTooltip);
            TOOLTIP_COLORS;
            onButtonClick = QUOTE((ctrlParent (_this select 0)) closeDisplay 0);
        };
    };
};

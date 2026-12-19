#include "script_component.hpp"
/*
 * Author: Krzyciu
 * Checks if the player can open the artillery computer.
 *
 * Return Value:
 * Can use computer <BOOL>
 */

alive ace_player
&& {[ace_player, QGVAR(artilleryComputer)] call ace_common_fnc_hasItem}
&& {[ace_player, objNull, ["isNotInside"]] call ace_common_fnc_canInteractWith}

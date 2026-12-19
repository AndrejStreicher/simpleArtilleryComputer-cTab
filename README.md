<p align="center">
    <img src="https://i.imgur.com/UkiM2LM.png" width="256">
</p>
<p align="center">
    <a href="https://arma4ever.pl/">
        <img src="https://img.shields.io/badge/Forum-Do%C5%82%C4%85cz-1d8521" alt="A4E Forum">
    </a>
    <a href="https://discord.com/invite/bUawduRKSC">
        <img src="https://img.shields.io/badge/Discord-Do%C5%82%C4%85cz-darkviolet" alt="A4E Discord">
    </a>
   <a href="https://www.youtube.com/@arma4everpl">
        <img src="https://img.shields.io/badge/YouTube-Subskrybuj-c4302b" alt="A4E YouTube">
    </a>
    <a href="https://github.com/Krzyciu/simpleArtilleryComputer/blob/main/LICENSE">
        <img src="https://img.shields.io/badge/License-GPL_3.0-yellow" alt="Mod License">
    </a>
</p>

# Simple Artillery Computer
The default Arma 3 artillery computer is not suitable for milsim-coop gameplay as its point-and-click nature seems to be way too unrealistic.</br>
However, playing with the artillery computer disabled makes artillery support way slower, especially when manned by an inexperienced player.</br>
Here is where <b>Simple Artillery Computer</b> comes into play.
<p align="center">
    <img src="https://i.imgur.com/0PlSFlW.png" width="1920">
</p>

## Usage
- To open the computer, the player must have the <b>Artillery Computer</b> item in their inventory. Charges are read from artillery within 25 m.
- Press "P" or use ACE Self-Interaction to open the dialog. The key can be changed in the addon's control options under [Simple Artillery Computer].
- Select the trajectory (LOW/HIGH) and the charge in the list on the left. Each charge shows its range.
- Enter own position as a grid reference: 3-5 digits per axis, the same number of digits for X and Y. The centre of the grid square is used. 5 digits per axis gives 1 m precision.
- (Optional) With a GPS, ACE MicroDAGR or cTab device (DK10, Android, MicroDAGR) in the GPS slot or inventory, click "Get GPS position" to fill in own position.
- Enter the target position in the same format.
- (Optional) Pick a keypad point inside the target grid square. The default (5) is the centre.
- Click "Calculate". The computer shows direction, gun elevation, distance and time of flight. Direction and elevation are in [mils](https://en.wikipedia.org/wiki/Milliradian). Errors are shown in the status bar at the bottom of the screen.

## Key notes
- Terrain elevation at both grids is taken into account. No need to add a correction manually.
- The gun's height is taken from the terrain at the own-position grid, so guns on bridges, ships or structures get a small error.
- When the ACE setting <i>Advanced Artillery Corrections</i> (`ace_artillerytables_advancedCorrections`) is enabled, the computer uses ACE's air resistance simulation, including air temperature and density. Wind is not included. Otherwise it uses a vacuum trajectory, which matches vanilla artillery.
- All inputs and results are saved when the display is closed, and kept after respawn.
- Make sure the gunner has selected the proper charge on the gun.

## Requirements
Newest versions of:
- [CBA](https://github.com/CBATeam/CBA_A3)
- [ACE3](https://github.com/acemod/ACE3)

## Credits 
Scripts and addons macros are based on [ACE3](https://github.com/acemod/ACE3) and [CBA](https://github.com/CBATeam/CBA_A3) projects.  

## License
Simple Artillery Computer is licensed under the GNU General Public License [GPL 3.0](https://github.com/Krzyciu/simpleArtilleryComputer/blob/main/LICENSE)

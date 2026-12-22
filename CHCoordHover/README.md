# CHCoordHover

![Swiss Coordinates (LV95) enabled in the 2D editor Status Display with the pointer coordinates in the footer](../rsc/chcoord2d.png)

![LV95 player coordinates displayed in the 3D view](../rsc/chcoord3d.png)

A CMake adaptation of the local CHCoordGui component for VBS4 26.2.
The original component can remain installed. Its double-click label is
independent of this component.

## Requirements

Build with CMake 3.20 or newer, MSVC x64 and the VBS4 Simulation SDK 26.2
Gears Studio header cache. Adjust DEPS and VBS4_ROOT in CMake if necessary.
This build produces an unsigned DLL for workstations with WIBU Feature 50.
The target machine needs the x64 Visual C++ runtime. Only CHCoordHover.dll
is deployed. The four SQF files are build inputs embedded in the DLL.

## Build

Open this directory in CLion with a Visual Studio x64 toolchain, or use
the following commands from Windows PowerShell.

    cmake -S . -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release
    ctest --test-dir build -C Release --output-on-failure

Linking deploys to MyComponents/CHCoordHover under VBS4_ROOT.
Set -DVBS4_AUTO_DEPLOY=OFF to build without copying. Exit VBS4 before
replacing a loaded DLL. Launch VBS4 with -window -admin after deployment.

## Native LV95 readout

Open the bottom-right Status Footer options on the 2D editor map. Click
the green Swiss Coordinates (LV95) row to toggle the readout. It starts
off and is local to the UI session. When enabled it uses a hidden field
on the right, temporarily narrowing existing fields to make room. In 3D
player view the standalone label still follows the local player. No mission
scripts or separate SQF installation are required.

CHCoordHover.cpp computes positions. CMake embeds FooterMenu.sqf and
FooterField.sqf via NativeFooter.h.in. Use the DLL built for VBS4 26.2.
The integration uses internal control IDs. Check them after a VBS update.

## Check in VBS4

1. Check the current PID in %TEMP%\CHCoordNative.log. Mode 0 uses the
   standalone fallback, 1 means the footer is present with LV95 off and
   2 means a native field is active. Row -2 means the menu is closed.
2. Enable LV95 over Bern. Near latitude 46.951083 and longitude 7.438632
   expect approximately E 2600000 N 1200000. Move the pointer and pan.
   textVerified=1 and changed=1 indicate distinct readbacks of the text.
   Inspect the screen for clipping. Readback cannot verify appearance.
3. Switch LV95 off and check the other fields return to their previous
   widths. Check a stock item, reopen the menu, and enable LV95 again.
4. During play, press M, hover in the admin map and return to player view.
   Rotate in place and walk straight. Only walking should change the player
   coordinates. The mathematical approximation is rounded to metres and
   limited to 45-49 degrees north, 5-11.5 degrees east.

## Temporary Status Footer experiment

Both probes are off by default. CMake embeds their SQF source. Rebuild
after edits. Before starting VBS4 create exactly one empty file in TEMP.

- CHCoordFooter.enable runs the read-only InspectFooter.sqf probe.
- CHCoordFooter.trial enables the separate FooterTrial.sqf insertion test.
  It appends LV95 to the eight- or nine-item list when opened, expands the
  menu temporarily, and checks for duplicates after editor changes. The new
  row has no selection handler. Leave it unselected during the experiment.

Read CHCoordFooter.log in TEMP for the current PID. The trial logs the
action, menu visibility, trial index, count, labels and menu rectangles.
Remove the trial marker while the same editor is still open to request
lbDelete of the test row. Check the log for the restored list. Probes
time out after 15 minutes. Clear the marker before another launch.

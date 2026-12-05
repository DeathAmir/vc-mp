VC-MP 0.1c - Windows x86 package

PACKAGE CONTENTS
- vc-mp.exe: original VC-MP launcher
- vcmp-svr.exe: dedicated server
- rcon.exe: remote console client
- mss/vcmp.flt: GTA Vice City multiplayer plugin
- server.ini: server configuration for running vcmp-svr.exe from this folder
- vcmp/vanilla.ini: configuration path preselected by the launcher
- *.dll: runtime dependencies copied by the build when required

CLIENT INSTALLATION
1. Extract this package into your GTA Vice City installation directory.
2. Keep vc-mp.exe beside gta-vc.exe.
3. Keep mss/vcmp.flt in the mss directory.
4. Start vc-mp.exe and enter your nickname, server address and port.

SERVER
1. Edit server.ini or vcmp/vanilla.ini.
2. Set AdminPassword to a private password before exposing RCON.
3. Run vcmp-svr.exe server.ini, or use Start Server in the launcher.
4. The default game port in the supplied configuration is 5192.
5. The RCON port is configured by the server configuration; allow it through your firewall only when needed.

RCON
Run rcon.exe with the server address, RCON port and AdminPassword, or use the launcher's Remote Admin Console fields.

This is a 32-bit Windows build. The package does not include GTA Vice City or any proprietary game files.

# Maiki Retro Server

A game server for Eudemons Online that targets the game's alpha: AccountServer, MsgServer and NpcServer, with the whole game database in English.

## What you need

- Windows, and Visual Studio 2026 (version 18), Community or above, with "Desktop development with C++": MSVC v145, Windows SDK 10.0.26100, C++ MFC for v145 (x86), C++ CMake tools for
  Windows.
- MariaDB 10.11 on 127.0.0.1:3306 (tested with 10.11.16, through the bundled MariaDB Connector/C 3.3.19). The port is compiled in.
- A client of the same version. The servers need its `map` folder and three of its settings files. They must be the client's own: with other maps the client and the server disagree about
  where a player can walk.

## Build

In a "Developer PowerShell for VS 2026", in this folder. First the bundled MariaDB connector, once:

```powershell
cmake -S vendor\mariadb-connector-c-3.3.19-src -B vendor\build -G "Visual Studio 18 2026" -A Win32 -DWITH_UNIT_TESTS=OFF -DWITH_CURL=OFF -DWITH_SSL=SCHANNEL -DCLIENT_PLUGIN_REMOTE_IO=OFF
cmake --build vendor\build --config Release --target mariadbclient libmariadb
```

then the servers:

```powershell
msbuild maiki.sln /m /p:Configuration=Release /p:Platform=Win32 "/t:AccountServer;MsgServer;NpcServer"
```

The programs go to `bin\Release`. Only Win32 (x86) can be built.

## Tests

```powershell
msbuild maiki.sln /m /p:Configuration=Release /p:Platform=Win32
vstest.console (Get-ChildItem bin\Release\*_tests.dll).FullName /Platform:x86
```

## The databases

With MariaDB running, and `$m` the path of its `mariadb.exe`:

```powershell
& $m -uroot --host=127.0.0.1 -e "CREATE DATABASE my_retro CHARACTER SET latin1; CREATE DATABASE account_retro CHARACTER SET latin1"
cmd /c "`"$m`" -uroot -h127.0.0.1 --default-character-set=latin1 --binary-mode my_retro < database\my_retro.sql"
cmd /c "`"$m`" -uroot -h127.0.0.1 --default-character-set=latin1 --binary-mode account_retro < database\account_retro.sql"
& $m -uroot --host=127.0.0.1 -e "CREATE USER 'retro_ms'@'127.0.0.1' IDENTIFIED BY 'change_me'; GRANT ALL ON my_retro.* TO 'retro_ms'@'127.0.0.1'; CREATE USER 'retro_acc'@'127.0.0.1' IDENTIFIED BY 'change_me'; GRANT SELECT, INSERT, UPDATE, DELETE ON account_retro.* TO 'retro_acc'@'127.0.0.1'"
```

If the servers are refused, MariaDB may know this computer as `localhost`: create both users once more for `'localhost'`, with the same rights.

| database | file | used by |
|---|---|---|
| `my_retro` | `database\my_retro.sql` | MsgServer, NpcServer: the complete game and its characters |
| `account_retro` | `database\account_retro.sql` | AccountServer: accounts, passwords, logins |

Loading `my_retro.sql` again erases every character, `account_retro.sql` every account. A character belongs to an account by its number (`cq_user.account_id`), so save and restore the two
together.

### The accounts

| account / password | character | |
|---|---|---|
| izanami / izanami | Izanami[PM] | Warrior, female |
| izanagi / izanagi | Izanagi[GM] | Mage, male |

Both are level 100 and stand in Cronus with the best equipment of their class (+9, soul 9, a 10% ward against an element; the shoes, which cannot have the others, soul 9 alone), every skill of their class, 100,000,000 gold in the
bag and as much in the warehouse, and three eudemons of level 100, evolved twice, +9:

- Izanami: WarriorP-atk, WarriorAtkHp, WarriorAtkDef
- Izanagi: MageM-atk, EudemonAdam, MageAtkDef

`[PM]` or `[GM]` in a name gives the game masters' commands of `docs\USAGE.md`; `[PM]` is the higher rank. More accounts: the same guide, section 7.
**Change these passwords, or delete the accounts, before anyone else can reach the server.**

## Run

`distributable\` holds the three server folders with their settings. Add the programs and the client's files (`$c` is the client's folder):

```powershell
foreach ($s in 'AccountServer', 'MsgServer', 'NpcServer') { Copy-Item "bin\Release\$s.exe" distributable\$s }
foreach ($s in 'MsgServer', 'NpcServer') {
    New-Item -ItemType Directory -Force distributable\$s\ini | Out-Null
    Copy-Item "$c\map" distributable\$s -Recurse
    Copy-Item "$c\ini\GameMap.ini", "$c\ini\AdditiveSize.ini", "$c\ini\TerrainNpc.ini" distributable\$s\ini
}
New-Item -ItemType Directory -Force distributable\MsgServer\gmlog | Out-Null
```

Start MariaDB, `AccountServer.exe`, `MsgServer.exe` (wait for `Account server login OK`), `NpcServer.exe`, each from its own folder. Close them in the reverse order.

### The client

- Its server list, `server.dat` in the client's folder, must name the AccountServer's address and the server name `MaikiRetro`:

  ```ini
  [Header]
  GroupAmount=1
  Group1=Cities

  [Group1]
  ServerAmount=1

  Server1=MaikiRetro
  Ip1=127.0.0.1
  Pic1=Server1
  ```

- It reaches the AccountServer on port 9958 and MsgServer on 5816; between the servers it is 9865. The servers accept connections from this computer only, so the client runs on the same
  machine.

### Settings that must agree

Every name, address and password in these files has at most 15 characters: a longer one is cut off without a word. The files are plain text without a signature.

- The server name: `SERVERNAME` in `MsgServer\shell.ini`, `NpcServer\config.ini` and `AccountServer\account.ini`, and the client's list.
- MsgServer's login: `LOGINNAME` and `PASSWORD` in `MsgServer\shell.ini` and `AccountServer\account.ini`.
- The game's database: `[Database]` in `MsgServer\shell.ini` and `NpcServer\config.ini`.
- The accounts' database: `AccountServer\gameserver.cfg` (most players, a number, address, user, password, database). It is used in place of `[Database]` in `AccountServer\config.ini`.
- `ENABLELOGINDELAY` in `AccountServer\config.ini`: seconds before logins are taken after a start. 0 suits one game server; with several, more than `POINTFEEINTERVALSECS`.

The windows, the console and the game masters' commands are in `docs\USAGE.md`.

## Third-party code

`vendor\mariadb-connector-c-3.3.19-src` is MariaDB Connector/C 3.3.19, unmodified, under the GNU Lesser General Public License 2.1 (its `COPYING.LIB`; the zlib it bundles under its own
licence, `external\zlib\LICENSE`). The servers link it statically; its full source is here, so they can be rebuilt against a changed copy.

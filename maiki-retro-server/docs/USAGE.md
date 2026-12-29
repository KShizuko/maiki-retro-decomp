# Using the three servers

How to read the servers' windows and how to operate them, once they are set up.

## 1. Game masters

The **character's name** decides; there is no flag in the database.

- **GM**: the name contains `[GM]` or `[PM]`. **PM**, the higher rank: the name contains `[PM]`. Capitals only.
- To make one: create the character, leave the game, then `UPDATE cq_user SET name='Somebody[PM]' WHERE name='Somebody';`. The whole name has at most 15 characters. Players cannot choose
  such a name themselves.
- Everything a game master says, commands included, is written to the `gmlog` folder in MsgServer's folder. The folder must be there: the server does not make it.
- A PM also gets the scripts' steps as lines in the chat (`1000160: [0,0]. type[1001] ...`); a GM does not.
- A GM who is not a PM cannot join a team.
- An account number of 1000 or less may log in when the server is full; one of 100 or less may use `/player`.

## 2. The windows

**AccountServer.** Left: uptime, how busy its two threads are, and the game servers, one character each: `=` logged in, `#` busy or full, `,` gone, `.` none. Right: logins and fee
messages in five minutes, players online and the most so far. Below: messages.

**MsgServer.** Left: start time, clock, and the milliseconds each thread needs per round (average and maximum; a rising number means a slow server). Right: players online and the most
so far, logins and logouts, traffic. Below: messages. The line at the bottom with **Talk** is the console (section 3), not chat. The panels are also written to
`Game server online.txt`.

**NpcServer.** Its round time, its monsters and its messages. **Do not press "no use", nor Enter in this window:** that button ends the program at once.

**Close** asks first in all three. It does not warn the players.

## 3. The MsgServer console

| command | what it does |
|---|---|
| `broadcast <text>` | a message to every player |
| `shutdown` | only **announces** the shutdown to the players; it stops nothing |
| `kickoutall` | disconnects and saves every player and closes the server for players until it is started again; it does not ask |
| `restartserver` | after `kickoutall`: the server starts again |
| `restartwindows` | after `kickoutall`: **restarts the computer** |
| `setmaxplayer <n>` | the most players, until the next start (800 at a start) |
| `kickoutcheat <n>` | which kinds of cheating disconnect a player (a bit mask), until the next start |

## 4. In-game commands

Typed in the chat, starting with `/`. Upper and lower case do not matter. With missing numbers, or without the rank, a command does nothing and says nothing. **GM** and **PM** name the rank needed; a
dash means everyone. Commands that name a player find only those on maps of the same map group as yours.

### Moving and looking

| command | rank | does |
|---|---|---|
| `/chgmap <map> <x> <y>` | GM | go to a map, e.g. `/chgmap 1000 161 361` (Cronus) |
| `/fly <x> <y>` | GM | go to a place on this map |
| `/find <name>` | GM | go to a player |
| `/pos` | - | your coordinates |
| `/mapdata <x> <y>` | GM | the data of a map cell |
| `/player all`, `/player map` | account 1 to 100 | players online; players on this map |
| `/statuslist` | PM | your active states |

### Your character

| command | rank | does |
|---|---|---|
| `/uplev <n>` | PM | add levels (to 130 at most; there is no way down). Stay at 100 or below: from 101 on there is no experience table, and dying can end in an error |
| `/pro <n>` | PM | change the profession: 10 Mage, 20 Warrior (a wrong number breaks the character) |
| `/superman` | PM | 500 more of each attribute |
| `/life [n]`, `/mana` | GM | life (full, or n); full mana |
| `/sp <n>` | PM | stamina |
| `/xp [n]`, `/fullxp` | PM, GM | the XP bar, up to 100 |
| `/awardmagic <magic> <level>` | PM | learn a skill (`cq_magictype.type`); it ends at about twice the level given, or the skill's highest |
| `/awardwskill <type> <level>` | PM | a weapon skill |
| `/attach <state> <power> <seconds> <times>` | PM | put a state on yourself |

### Items and money

| command | rank | does |
|---|---|---|
| `/awarditem <item>` | PM | one item, by its number in `cq_itemtype` |
| `/awarditem <item> <bonus> [soul] [gem]` | PM | one piece of equipment with extras, below |
| `/awardmoney <n>` | PM | gold, to 1,000,000,000 in all |
| `/奖品` ("prize") | - | claim a waiting prize of your account |

To find numbers: `SELECT id+0, name FROM cq_itemtype WHERE name LIKE '%Stone%';`

**`/awarditem` with extras.** Values from the left; leave off what you do not need, write 0 to skip one.

| value | allowed | meaning |
|---|---|---|
| item | the number in `cq_itemtype` | equipment only; its last digit, 0 to 4, is the quality |
| bonus | 0 to 9 | the +1 to +9; shoes can have none |
| soul | 0 to 9 | the soul level |
| gem | 1038000 to 1038110, in tens | a ward against an element; it needs bonus 9 and soul 9 |

Example: `/awarditem 410224 9 9 1038110` gives the best blade with +9, soul 9 and a 10% ward against wind.

**A eudemon:** give its egg (108 and four more digits, e.g. `/awarditem 1081000`), never the eudemon itself (107...): without an egg it arrives empty and cannot be called.

### Players and the world

| command | rank | does |
|---|---|---|
| `/kickout <name>` | GM | disconnect a player |
| `/kickoutall` | GM | **stops the server for everyone but you**, as the console's |
| `/setmaxplayer <n>`, `/kickoutcheat <n>` | PM | as the console's |
| `/千里传音 <word>` ("thousand-mile voice") | GM | a message to everyone; only the first word is sent. The console's `broadcast` sends a sentence |
| `/查询 <name>` ("query") | - | the contribution of a member of your legion |
| `/焰火`, `/焰火2 <text>` ("fireworks") | GM | fireworks; the second writes up to 8 letters |
| `/reloadaction <id>`, `/reloadaction 0` | GM, PM | read one script (`cq_action`) again; all of them |
| `/reloadmagictype` | PM | **do not use:** it reads the wrong table and breaks every skill until a restart |

A Debug build of MsgServer has more commands that ask for no rank at all, one that gives oneself any name among them. **Never let players onto a Debug build.**

## 5. Starting and stopping

Start MariaDB, then `AccountServer.exe`, `MsgServer.exe` (wait for `Account server login OK`) and `NpcServer.exe` (its monsters come ten seconds after `Login game server ok`), each from its
own folder. Stop them in the reverse order. With players online:

1. Console: `broadcast` a warning, and wait.
2. Console: `kickoutall`.
3. Close NpcServer, then MsgServer (let it finish), then AccountServer.

Ending MsgServer in any other way loses what the players won since their last save.

## 6. Take care

- `/reloadaction 0` can crash a running server: only without players.
- Item, level, profession and skill commands change the database at once, and nothing undoes them.
- `setmaxplayer 0`, or with a word for the number, refuses every login while anyone is online.
- A game master's name is all it takes: give `[PM]` only to people you trust with the server.
- The servers accept connections from this computer only.

## 7. Accounts

There is no registration: an account is two rows in the AccountServer's database (`DATABASENAME` in its `config.ini`), a name and a password of 1 to 15 plain characters. The password stands in the table as it is typed.

```sql
INSERT INTO account SET name='somebody', password='secret', sex=0, age=0, phone='', email='', address='', idnumber='';
INSERT INTO point001 SET account_id=LAST_INSERT_ID(), type=1, point=1000, pointtime=0, online=0, licence=0, netbar_ip='', ip_mask='';
```

Playing is free (`FREE_DEBUG=1` in `account.ini`). `netbar_ip` and `ip_mask` must be empty, never NULL. An account has one character.

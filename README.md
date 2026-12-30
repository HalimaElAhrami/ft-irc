# ft_irc

An IRC server written from scratch in **C++98**, using TCP sockets and a single `poll()` loop. Several clients can connect at the same time, join channels and talk to each other.

This is the *ft_irc* project from the 42 curriculum, built by a team of two.

![Demo: two clients connect, chat and manage a channel](demo/ft_irc.gif)

*Replay of a real session with two clients. [Video version (MP4)](demo/ft_irc.mp4).*

## Features

- Several clients handled in one process, without threads or `fork`
- Non-blocking sockets
- Commands received in several pieces are put back together before they are run
- Password required before using channels
- Channels with operators, invitations, topics and user limits
- Clean stop with `Ctrl+C`

## Build and run

You need a C++ compiler. Tested on macOS with Clang.

```bash
c++ -Wall -Wextra -Werror -std=c++98 *.cpp -o ircserv
./ircserv <port> <password>
```

The port must be between 1024 and 65535. Example:

```bash
./ircserv 6667 secret
```

## Try it

Open another terminal and connect with `nc`:

```bash
nc localhost 6667
```

Then type:

```
PASS secret
NICK alice
USER alice 0 * :Alice
JOIN #general
PRIVMSG #general :Hello everyone
```

Open a third terminal with another nickname to see the messages arrive.

## Commands

| Command | Example | What it does |
|---|---|---|
| `PASS` | `PASS secret` | Sends the server password |
| `NICK` | `NICK alice` | Sets the nickname |
| `USER` | `USER alice 0 * :Alice` | Sets the username and real name |
| `JOIN` | `JOIN #general` | Joins a channel, or creates it |
| `PART` | `PART #general` | Leaves a channel |
| `PRIVMSG` | `PRIVMSG bob :Hi` | Sends a message to a user or a channel |
| `TOPIC` | `TOPIC #general :News` | Shows or changes the topic |
| `NAMES` | `NAMES #general` | Lists the users |
| `INVITE` | `INVITE bob #general` | Invites a user (operator) |
| `KICK` | `KICK #general bob :Bye` | Removes a user (operator) |
| `MODE` | `MODE #general +i` | Changes the channel mode (operator) |
| `PING` | `PING 42` | Checks the connection |
| `QUIT` | `QUIT :Bye` | Disconnects |

The first user to join a channel becomes its operator.

| Mode | Effect |
|---|---|
| `+i` / `-i` | Invite-only channel, on or off |
| `+l <n>` / `-l` | User limit, on or off |

## How it works

`poll()` waits for activity on every socket. A new connection creates a `Client`. Incoming data is added to that client's buffer, and each complete line is split into arguments and sent to the matching command handler.

For example, here is what happens when a client sends `JOIN`:

![Sequence diagram of the JOIN command](digrams/Newclient%20Flow.png)

| File | Role |
|---|---|
| `main.cpp` | Reads the arguments, sets up signals, starts the server |
| `server.cpp` | Sockets, `poll()` loop and commands |
| `client.cpp` | State of one connected user |
| `channel.cpp` | Members, operators, invitations and modes |
| `Numeric_replies.hpp` | Error messages |

More diagrams: [classes](digrams/Class%20Diagram.png), [main loop](digrams/Server%20Main%20Execution%20Flow.png), [JOIN in detail](digrams/join%20diagram.png), [activity](digrams/Activity%20Diagram.png), [use cases](digrams/Use%20Case%20Diagram.png).

## Known limitations

- Modes `+k`, `+t` and `+o` are not implemented yet.
- `LIST` and `NOTICE` are accepted but do nothing yet.
- Two clients can use the same nickname.
- Channels are not fully cleaned up when a user leaves: a client that disconnects without `QUIT` stays in the user list, and a former operator stays in the operator list.
- Tested with `nc`; the welcome replies expected by graphical IRC clients are not sent.

## Authors

- [HalimaElAhrami](https://github.com/HalimaElAhrami)
- [moouhidaa](https://github.com/moouhidaa)

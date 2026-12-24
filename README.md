# Need for Speed: Most Wanted (Xbox 360): native PC port

A native x86-64 PC port of the 2005 Xbox 360 game, built by static recompilation: the game's PowerPC code is
translated to C++ ahead of time, with no CPU emulation at run time.

> **Bring your own copy. No game files are included.** This repository holds only the port's own code. The game
> is built locally from the player's own legally obtained copy. This project is not affiliated with or endorsed
> by the game's publisher; all icons and artwork here are original.

The game runs on Windows with Direct3D 12 or Vulkan. It has not been run on Linux or a Steam Deck. The launcher in
`launcher/` builds the game from your copy: see [docs/phase7-launcher.md](docs/phase7-launcher.md). Download it from the
[releases page](https://github.com/Sbreland18/NFSMostWanted-port/releases); v0.1.0 is an early version.

What is left: [docs/open-items.md](docs/open-items.md). The engineering specification is [CLAUDE.md](CLAUDE.md).

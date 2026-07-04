# TC Dot Chat (client addon)

Press **`.`** to open the chat box with a leading dot already typed — exactly like
**`/`** opens it for slash commands. Handy for the server's `.`-commands
(`.bot add`, `.additem`, …) so you don't have to press Enter and type the dot.

Pure client-side UI. **No server changes or rebuild** — the WoW client decides what
a keypress does, so this is done with a key binding, not TrinityCore.

## Install

Copy the `TCDotChat` folder into your WoW client's AddOns directory:

```
<WoW client>/Interface/AddOns/TCDotChat/
```

(so you have `Interface/AddOns/TCDotChat/TCDotChat.toc`). Enable "Load out of date
AddOns" at the character-select AddOns screen if needed, then log in (or `/reload`).

## Use

- On first login the addon **auto-binds `.`** to open chat (only if `.` is free).
  Just press `.` in the world and the chat box opens with a `.` ready — type
  `bot add Followerone`, Enter.
- It only auto-binds **once**, so if you later rebind `.` yourself it won't fight
  you. To (re)bind manually: **Options → Key Bindings → TC Dot Chat → "Open chat
  with a leading dot (.)"** and press the key you want.

## Notes

- `## Interface: 120005` targets client **12.0.5**; bump it if your build differs
  (only affects the out-of-date warning).
- If `.` doesn't grab on first login (non-US keyboard layout, or it was already
  bound), use the Key Bindings menu above to bind it to whatever key `.` is on your
  layout.

Herdr TUI handles panes, tabs, and workspaces inside the terminal.
Its default prefix is Ctrl+B. Press and release the prefix, then press the
next key. The help panel shows the active bindings for the running session.
Omarchy ships a Herdr TUI configuration with Ctrl+Space as the prefix.
With that setup, press Ctrl+Space, release it, then press ? for Herdr help.
Omarchy also opens its Herdr keybindings menu with Super+Ctrl+K.
Use the prefix configured for the current Herdr session.
If prefix shortcuts fail, check the configured prefix first. In a VM, if
the configured chord still fails with the guest terminal focused, check
whether the host or VM viewer intercepts it. Mouse controls remain available.

Common Herdr TUI defaults (custom bindings and versions can differ):

- Help: prefix then ?
- Split into side-by-side panes: prefix then lowercase v.
- Split into stacked panes: prefix then minus.
- Focus left, down, up, or right: prefix then h, j, k, or l.
- Cycle panes: prefix then Tab. Close pane: prefix then x.
- Toggle pane zoom: prefix then z. Enter resize mode: prefix then r.
- Create tab: prefix then c. Next or previous tab: prefix then n or p.
- Select a tab by number: prefix then 1–9.
- Open workspace picker: prefix then w. Create workspace: prefix then Shift+N.
- Open Go To: prefix then g. Toggle sidebar: prefix then b.
- Detach from the session: prefix then q.

Set up a first project workspace

1. Open a terminal in your project folder and run `herdr`. An empty session
   opens its first workspace automatically. If you reattach to an existing
   session, select your project's workspace in the sidebar or create one
   with prefix then Shift+N. Check the shell is in your project with `pwd`
   and use `cd` to go there if needed.
2. Start with one tab and two panes. Leave the first pane as a shell for
   project commands. Right-click the pane to split it, or press the prefix
   then lowercase v to add a pane on the right. Click a pane to focus it and
   drag the divider to resize it.
3. In the second pane, check the project directory and start your installed
   coding agent, for example `codex`. A workspace groups the project, tabs
   group different tasks, and panes let you see terminals side by side.
4. Press the prefix then q to detach. Your panes and agents keep running
   in the background. Run `herdr` again to return to the default session.

Sources:
https://omarchy.org/manual/tuis/
https://herdr.dev/tui/docs/quick-start/
https://herdr.dev/tui/docs/keyboard/
https://herdr.dev/tui/docs/config-reference/

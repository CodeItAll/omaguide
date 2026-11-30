# Omarchy Guide

I built Omarchy Guide after coming back to Linux. It had been a while since I’d used Linux or relied on keyboard shortcuts, and I wanted an easy way to ask for help without interrupting what I was doing in the terminal. Building it gave me a way to learn the shortcuts again and make my first app for Omarchy.

![Omarchy Guide showing a terminal question and a follow-up](preview.png)

## Install the prebuilt package

Omarchy Guide supports x86_64 and was tested on Omarchy 4.5.0-3.

1. Open **Releases** on the GitHub repository and download `omaguide-0.1.0-5-x86_64.pkg.tar.zst` from the release assets.
2. Open a terminal in the folder where you saved the package and run:

   ```sh
   sudo pacman -U ./omaguide-0.1.0-5-x86_64.pkg.tar.zst
   ```

## Using Omarchy Guide

Open **Omarchy Guide** from the Omarchy launcher. Ask about shortcuts, workspaces, or settings. The guide reads your current Omarchy keybindings and uses the recent conversation to suggest what to practice next. You can also ask about Herdr TUI shortcuts, such as “How do I split a pane in Herdr?” The guide uses Herdr’s default keymap and reads shortcut overrides from your local Herdr configuration. Check the help panel inside Herdr for the active keymap. Start a new chat to reset the conversation context. The agent picker lists supported installed agents (Codex and Grok) and starts on your Omarchy default when supported. Switching keeps the current chat.

Enable **Voice** and select **Dictate** to use Superwhisper. Select **Stop dictation** when you finish speaking. If Superwhisper copies the text to the clipboard, paste it into the question before sending.

Use **Capture region** to select part of the screen and review the preview. Use **Text snippet** to paste a log or configuration excerpt. Remove a region or clear a snippet to omit it from the next message. Sending shares the question, recent chat, active Omarchy shortcut descriptions, local Herdr shortcut overrides, and attachments with the selected agent using its local CLI account. Screenshots use Codex. Both agents accept text snippets. Screenshot images and raw snippets are supplied on the turn in which they are attached. The app keeps the chat in memory. The selected CLI may keep its own records. The app removes the temporary screenshot after the reply or when you close the app.

| Key | Action |
| --- | --- |
| Enter or Ctrl+Enter | Send |
| Ctrl+Shift+S | Select a screen region |
| Ctrl+R | Choose a supported shortcut from the latest reply |
| Ctrl+D | Start or stop dictation when Voice is enabled |
| F1 | Open keyboard help |
| Ctrl+Q | Quit |

After a reply, press **Ctrl+R** to list matching supported actions, then use **↑/↓** and **Enter** to run one. Press **Esc** to dismiss the list. The guide supports terminal, keybindings, workspace navigation, monitor focus, and directional window focus or swaps when it recognizes their live bindings. Window actions start from the most recently focused other window on the current workspace.

The app requires a configured Codex or Grok CLI for conversational answers, Omarchy and `grim` for region capture, and Superwhisper for optional dictation. If the selected agent is unavailable, the guide shows matching active keybindings when it can retrieve them.

## Build from source

From the repository root, run `./bin/build` to build the executable at `build/omaguide`. Run `./bin/test` for the Qt tests or `./bin/install` to build and install the Arch package.

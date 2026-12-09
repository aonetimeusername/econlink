# EconLink 1.2

EconLink is the economics sibling of MathLink: it turns a Casio fx-CG50
graphing calculator into a chat window for **macroeconomic policy, growth,
unemployment, inflation, living standards and poverty** (Cambridge IGCSE
Economics, sections 4.1–4.7, 5.1 and 5.2). You type a question on the
calculator (or dictate it into the Mac microphone), press F1, and a small app
on your Mac sends it to the AI you are signed in to (Claude Code by default,
or the Codex CLI). The answer comes back to the calculator in two parts:
**WRITE ON PAPER** (the answer as you would write it) and **EXPLANATION** (the
key reasoning in a few sentences). A bank of **265 ready answers** and 28 revision notes are on the
calculator itself and work without the Mac.

*Русская версия: [README.ru.md](README.ru.md).*

## What you need

- A **Casio fx-CG50** that can run add-ins (`.g3a` files).
- A **Mac with macOS 13 or newer** (Apple Silicon or Intel).
- A **USB data cable** for the calculator.
- **Apple Command Line Tools** (`/usr/bin/python3` and `swiftc`).
  If they are missing, run `xcode-select --install` in Terminal.
- **Your own AI sign-in**, one of:
  - **Claude Code** (default), installed and signed in with your own account, or
  - **Codex CLI**, installed and signed in with your own ChatGPT account.
- Optional: permission for the **microphone** and **speech recognition** on the
  Mac, if you want to dictate with F6.

Nothing else is bundled: no account, no key, no model. Your questions go to the
AI service under your own account and its terms. The ready answers and the
revision notes need none of this: they work on the calculator alone.

## Install

1. Download `econlink-1.2.zip` from the
   [latest release](https://github.com/aonetimeusername/econlink/releases/latest)
   and unzip it. You get a folder `EconLink-1.2`.
2. Open **Terminal** and go into that folder, for example:
   ```sh
   cd ~/Downloads/EconLink-1.2
   ```
3. Check that everything is in place (this changes nothing):
   ```sh
   /usr/bin/python3 installer.py --check
   ```
4. Build and install the Mac app:
   ```sh
   /usr/bin/python3 installer.py --app-only
   ```
   It is compiled on your Mac from `host/` and installed as
   `~/Applications/Econ Link.app`, plus a starter
   `~/Applications/Open EconLink.command`. Add `--backend codex` to use Codex.
5. Put the add-in on the calculator: connect the USB cable, press **F1 (USB
   Flash)** on the calculator, then run
   ```sh
   /usr/bin/python3 installer.py --calculator-only
   ```
   The installer checks that the drive really is the calculator, keeps a copy
   of an older `ECONLINK.g3a`, verifies the copy and ejects the drive.
   Without the installer: copy `calculator/ECONLINK.g3a` to the top level of the
   calculator drive and eject it.

If macOS refuses to load `libusb-1.0.dylib` the first time, open **System
Settings → Privacy & Security** and allow it there. You do not need to switch
any protection off.

EconLink can be installed next to the other Link apps (MathLink, ChemLink, BioLink, PhysLink). Only one Mac
app can talk to the calculator at a time: **quit the others on the Mac before
you start Econ Link.**

## Every day

1. On the Mac, open `~/Applications/Open EconLink.command` (or Econ Link.app).
2. On the calculator, open **MENU → EconLink** *without* the cable, then plug
   the cable in. Wait for **Mac connected**.
3. Type or dictate the whole question and press **F1**.

Without the Mac: open **MENU → EconLink** and press **F4 twice** for the ready
answers, or **OPTN** for the revision notes.

## How the answers are built

Longer answers follow four layers, picked by the command word of the question:
the fact, an example country with figures to compare, a chain of *because →
therefore → consequently*, and a *however / it depends on* judgement. The
ready answers, the notes and the AI instruction all use the same layers.

For a multiple-choice question type the stem, then **F5 → A)** and the first
option, **F5 → B)** and the second, and so on.

## Keys

| Key | What it does |
|---|---|
| **F1** / EXE | send the question; on an answer: write a reply in the same chat |
| **F2** / ALPHA | letters (abc, red key labels) or numbers (123) |
| **F3** | chat history |
| **F4** | phrase list with search; **F4 again**: ready answers |
| **F5** | symbols: `->`, `A)` `B)` `C)` `D)`, `%`, `$`, space |
| **F6** | Mac microphone: start / stop dictation; check the draft, F1 sends it |
| OPTN | chat menu: ready answers, history, reply, new chat, question forms, retry, cancel, revision notes |
| F2 / F3 on an answer | pick option 1 or 2 when the AI asks to clarify |
| ↑ ↓, F5/F6 | scroll an answer, page by page |
| MENU | quit |

**Ready answers** (F4 twice, or OPTN, offline). 265 answers: definitions, explain and analyse questions, 6–8 mark discussions and an English–Russian vocabulary of 83 terms. Type the start
of a word (`infl`, `fisc`, `monet`, `interest`, `supply`, `growth`, `unemp`, `hdi`, `poverty`, `discuss`), pick with ↑/↓, EXE opens the answer. On an answer,
F1 asks the AI the same question (needs the Mac) and F2 copies the question
into your draft so you can change it. The full list is in
`answers/answer-list.txt`.

**Phrases (F4).** 275 question phrasings in English: *Define…*, *Explain two…*, *Analyse how…*, *Discuss whether…*, *Using information from the extract…*, *Which of the following…*, *(8 marks)*. EXE inserts the phrase at the cursor; F1
sends. The full list is in `phrases/phrase-list.txt`.

**Question forms** (OPTN): multiple choice, long answer with marks, define a term, compare, discuss or evaluate (6–8 marks), the effect of a policy, a conflict between two aims, causes and consequences, how something is measured, a data or extract question, calculation, a diagram in words. Every form is sent to the AI.

**Revision notes** (OPTN, offline): 28 notes in seven groups: government aims and fiscal policy, monetary and supply-side policy, growth and unemployment, inflation and deflation, living standards and poverty, exam help (the four layers, calculations, multiple choice), and the English–Russian vocabulary.

## How it works

```
 fx-CG50                      USB cable                  Mac
┌──────────────────┐   (fxlink bulk messages)   ┌─────────────────────────────┐
│ ECONLINK.g3a     │ ─────── question ────────▶ │ Econ Link.app (window, mic) │
│ editor, phrases, │                            │   └ bridge.py (PyUSB+libusb)│
│ answers, notes   │ ◀────── answer ─────────── │       └ claude -p  /  codex exec
└──────────────────┘   plain text, ≤ 7900 chars └──────────────┬──────────────┘
                                                               │ your sign-in
                                                               ▼
                                                     AI model (Claude / Codex)
```

- The calculator add-in is C on the [gint](https://git.planet-casio.com/Lephenixnoir/gint)
  kernel and shares its editor, USB link and phrase search with
  [MathLink](https://github.com/aonetimeusername/mathlink).
- `bridge.py` runs your CLI with a fixed economics-tutor instruction
  (sections 4.1–4.7, 5.1 and 5.2, the four answer layers, definitions and calculations) and no tools, turns the reply into plain ASCII and sends it
  back. Requests time out after 150 s.
- The add-in writes nothing to USB until the Mac app says it is ready, so a
  plugged-in cable with no Mac app running does not slow the calculator down.
- API keys in the environment are ignored on purpose: the bridge uses the CLI's
  own sign-in.
- Dictation uses Apple's Speech framework; nothing goes to the AI until you
  confirm the text on the calculator.
- Chat history is stored only on your Mac:
  `~/Library/Application Support/EconLink/conversation.json`.

Models are set at the top of `host/bridge.py` (Claude `claude-sonnet-5-5`,
effort `medium`; Codex `gpt-6.1-sol`, reasoning `medium`, tier `fast`).

## Limits — please read

- **Answers can be wrong**, the ready ones too. Check definitions, figures and whether the answer fits the command word.
  EconLink is a study helper, not an authority.
- **Not for exams.** The calculator's Exam Mode blocks third-party add-ins.
- For AI answers the Mac must be on, awake and online. Keyboard input is Latin
  letters; dictation also accepts Russian. Answers come in English. A question
  can be up to 2047 bytes.
- The Mac app window is in Russian; the calculator screens are in English.

## Build from source

**Mac app.** `installer.py` does it. By hand:
```sh
swiftc -O -parse-as-library -target arm64-apple-macosx13.0 \
  host/EconLink.swift host/Voice.swift -o EconLink
```
(use `x86_64-apple-macosx13.0` on Intel), then assemble `Econ Link.app`:
binary in `Contents/MacOS/`, `host/Info.plist` in `Contents/`, `bridge.py`,
`chat.py`, `service.py`, `topics.txt`, `lib/` in `Contents/Resources/`.

**Calculator add-in.** Install the [fxSDK](https://git.planet-casio.com/Lephenixnoir/fxsdk)
with sh-elf-gcc, gint, fxlibc and OpenLibm, then:
```sh
cd calculator
fxsdk build-cg
```
This writes `ECONLINK.g3a`. The shipped file was built with gint 2.11.0-91 and
GCC 14.1.0; this release was not rebuilt. `calculator/make_icons.py` draws the
two 92x64 menu icons: `python3 make_icons.py icon-uns.png icon-sel.png`.

**Content.** Phrases live in `calculator/phrases.c` (the same data is in
`phrases/phrase-catalog.json`), ready answers in `calculator/answers.c`, revision notes in `calculator/notes.c`.

## Licence

MIT, see `LICENSE`. Third-party parts (gint, fxlibc, OpenLibm, libgcc inside the
`.g3a`; PyUSB and libusb in `host/lib/`) keep their own licences, listed in
`THIRD-PARTY-NOTICES.md`.

Made by NAZAROFF.STUDIO — https://nazaroff.studio

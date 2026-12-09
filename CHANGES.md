# Changes

Dates are from the project's build notes (2026).

## 1.2 — 1 December
- Answers in four layers, picked by the command word: fact, example country
  with figures, a because / therefore / consequently chain, and a however /
  it depends on judgement. The AI instruction, the question forms, the notes
  and every ready answer use them.
- English–Russian vocabulary: 83 terms in the notes and in the ready answers.

## 1.1 — 1 December
- Calculator: the add-in writes nothing to USB until the Mac app says it is
  ready. Before this, a plugged-in cable with no Mac app running made the
  calculator slow and could hang it.

## 1.0 — 29 November
- First version: government macroeconomic intervention, fiscal, monetary and
  supply-side policy, growth, unemployment, inflation, living standards and
  poverty. Shares the calculator editor, USB link, phrase search and Mac
  bridge with MathLink.
- Ready answers on the calculator (F4 twice) and revision notes built from one
  text file; F5 symbols for multiple-choice options, `%` and `$`; own icon.

## Packaging of this public release (9 December)
- Calculator sources and `ECONLINK.g3a` are the 1.2 build as installed on the
  calculator; nothing was rebuilt. It holds 275 phrases, 265 ready answers and
  28 notes.
- `bridge.py`: the USB error hint now points to `installer.py`.
- `installer.py` builds the Mac app from source on the user's Mac (no prebuilt
  Mac app is shipped); `--backend codex` switches the AI.

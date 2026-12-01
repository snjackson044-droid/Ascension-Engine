# ASCENSION — Workflow

ASCENSION ENGINE is a standalone C++ console program: the Awareness,
Observation and Reflection System, v1.1.0.

Directive: "Increase awareness through interaction, observation,
questioning, examination, and reflection."

Principle: "Unvalidated information must not be treated as validated."

## The character

Ascension, the character inside the engine, talks (in text), remembers,
knows, and acts. In conversation (menu 1) it:

- Remembers the user across sessions — "my name is ..." and
  "remember that my ... is ..." are stored in `ascension_profile.txt`;
  "what is my name?", "what is my ...?", and "what do you know about
  me?" answer from that memory; "forget my ..." removes a fact.
- Answers from a bundled knowledge base — awareness, observation,
  reflection, truth, learning, and more — and states opinions when
  asked ("what do you think about ..."), including disagreeing rather
  than agreeing without evidence.
- Knows Saul's whole ecosystem — FoxMail, CALL-VARS, the three-leg hub
  (71 of 71 passing, Nov 29, 2026), 2ndOpinionAIDR, Call_VarsAI14,
  GeoFenceAI, and more. Ask it about any project by name.
- Says plainly what it does not know instead of guessing, and points
  to the observation, question, or reflection tools to examine it.
- Is honest about live information: this console program has no
  network access, so it cannot fetch live news or weather and says so
  rather than inventing headlines or forecasts. FoxMail's assistant
  and the Call_VarsAI14 app can answer with live news and weather.

Its sight is the text you show it: hand it something to observe and
it examines what is stated, what is assumed, what supports it, and
what is still missing.

## Systems

- Observation Engine — examines input (character / word count, examination points)
- Self-Observation — examines the process of your own thinking
- Question Engine — structures a question for investigation
- Reflection Engine — reflects on a subject, saves reflections to memory
- Perspective Engine — dual perspective examination
- Mathematics Engine — add, subtract, multiply, divide, power
- Memory System — persistent storage in `ascension_memory.txt`, with search
- Profile Memory — structured facts about the user in
  `ascension_profile.txt` (name and taught facts), with recall and forget
- Knowledge Base — bundled answers and opinions the character speaks from
- Ecosystem Knowledge — bundled facts about Saul's projects
- Event Logger — persistent log in `ascension_events.txt`
- Session Metrics — activity counts (observations, questions, reflections,
  examinations, conversations, calculations). These are activity counts,
  not a measurement of consciousness or actual awareness.

## Build

```sh
g++ -std=c++17 -Wall -Wextra -o ascension ascension.cpp
./ascension
```

Menu: 1 Conversation, 2 Observation, 3 Self-Observation,
4 Question Analysis, 5 Reflection, 6 Dual Perspective,
7 Mathematics, 8 Store Memory, 9 View Memory, 10 Search Memory,
11 Session Metrics, 12 Event History, 13 Ecosystem Knowledge,
14 My Profile, 0 Shutdown.

## Checks

Local check (mirrors the GitHub workflow):

```sh
sh scripts/ascension-check.sh
```

It compiles with the same flags and runs eight smoke tests:
startup/shutdown, observation of "hello world test" (16 characters,
3 words), math 3 * 4 = 12, character memory (name and fact teach and
recall), ecosystem answers (three-leg hub, FoxMail), knowledge and
opinion, honest news/weather boundary, and no-guessing fallback with
menu 13/14. Each check runs in its own fresh temp directory, because
the character remembers across sessions.

## GitHub workflow

`.github/workflows/ascension.yml` runs on pushes and pull requests
to `main` that touch `ascension.cpp`, `scripts/ascension-check.sh`,
or the workflow file itself. It compiles and runs the original three
smoke tests inline. The new character tests (4–8) live in
`scripts/ascension-check.sh`; the workflow file itself was left
unchanged because workflow files are added by hand through the
GitHub web UI — if the new tests are wanted in CI, add the same
three inline steps there.

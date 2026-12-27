---
summary: Two-hour Steam Frame chapter architecture, opening draft, script format, and visual coverage plan.
status: planned
tags: [content, steam-frame, script]
private: false
---

# Steam Frame Video - Chapter Plan

## Structure

These are duration budgets adding up to 120 minutes, not final upload timestamps. Recalculate chapters from the edited export. “Results” means sourced analysis until original testing exists.

| ID | Budget | Viewer question | Content and evidence | Visual coverage |
|---|---|---|---|---|
| CH01 | 3 min | Why watch this deep dive? | Central question, evidence path, scope, and preview of the key tradeoff | Host, accurate product visual, simple roadmap |
| CH02 | 7 min | What is Steam Frame? | Define VR, streamed play, standalone play, and intended use cases; distinguish the other Steam devices | Device/use-case diagram; brief terminology cards |
| CH03 | 12 min | What hardware choices shape the experience? | Verified current specs; optics/display, fit, controls, tracking, audio, battery; explain what specs cannot prove | Annotated hardware diagrams, readable spec groups, physical detail if available |
| CH04 | 15 min | How does PC streaming actually work? | Host render → encode → wireless transport → decode/display; adapter/network setup; latency and compression questions | Signal-path diagram; setup footage; test conditions |
| CH05 | 12 min | What can run locally, and what does compatibility mean? | Operating system, native/translated execution, verification scope, game-specific limits; separate streamed and local behavior | Compatibility decision tree; documented game examples |
| CH06 | 8 min | What does setup and daily use involve? | Pairing, updates, launch flow, boundaries, recovery, accessibility questions; claims need documentation or footage | Real walkthrough if available; otherwise labeled sourced steps |
| CH07 | 18 min | How does it perform in representative situations? | Workload matrix, frame delivery, visual quality, tracking, wireless conditions; failures and variation | Captured tests or attributed findings; consistent comparison tables |
| CH08 | 10 min | What is it like to wear and use for longer sessions? | Fit, glasses, heat, fatigue, controls, audio, battery method and observations; identify subjective limits | Fit/detail footage, session log, battery timeline if measured |
| CH09 | 10 min | What changes for Linux users and tinkerers? | Verify actual host support, software versions, supported versus experimental paths, recovery and maintenance | Documented workflow, terminal footage only where explanatory |
| CH10 | 10 min | How does it compare for different users? | Same-date cost/scope, existing-library use, setup friction, strengths and tradeoffs; disclose unmatched conditions | Audience/use-case comparison, sourced ownership costs |
| CH11 | 8 min | What are the strongest objections and unknowns? | Counterarguments, gaps, durability/support questions; what would change the conclusion | Evidence/unknowns table, limitations card |
| CH12 | 7 min | Who is it for, and what is the final answer? | Return to the opening question; audience-specific conclusion, remaining unknowns, sources/corrections location | Host, concise decision table, end screen |

If a chapter lacks evidence, narrow its promise or remove it. Put optional protocol detail or a long compatibility list in companion notes rather than interrupting the main argument.

## Chapter scripts

- [[13 Content Creation/Projects/Steam Frame Video/Scripts/CH01 - Opening|CH01 — Opening]] — spoken draft with visual cues and access-disclosure options; approximately three minutes.

Keep full narration in `Scripts/`, one note per chapter. Use this plan for the overall structure and the table below for coordinating narration, evidence, and visuals.

## Script working layout

Write one row per beat. Link evidence IDs to the research note and file IDs to the production board.

| Beat | Spoken narration / cue | Visual / asset | Sound | Evidence | Duration |
|---|---|---|---|---|---|
| CH04-B01 | “Streaming is a chain of work. To understand a problem, first locate which part of that chain could cause it.” | A01 signal-path diagram, reveal one step at a time | Voice only | Explanatory framing; verify device-specific implementation separately | Read aloud to time |
| CH04-B02 | Explain the verified connection arrangement | A02 setup diagram or recorded setup | Voice; useful setup sound only | C02 plus current documentation | To measure |
| CH04-B03 | Present the selected network-condition comparison, including limits | A03 test table and corresponding footage | Voice above game audio | T02 if performed; otherwise attributed source | To measure |

## Chapter-level quality pass

- What question is answered, and can the answer be stated in one sentence?
- What evidence changes the viewer's understanding?
- Is technical detail explained before it is needed?
- Does the visual show what the narration claims?
- Is the strongest limitation or counterargument addressed?
- Does the next chapter follow naturally from the answer?

## Related

- [[13 Content Creation/Projects/Steam Frame Video/Steam Frame Video - Brief|Project brief]]
- [[13 Content Creation/Projects/Steam Frame Video/Steam Frame Video - Research|Research and tests]]
- [[13 Content Creation/Guides/Recording and Visual Layouts|Recording and Visual Layouts]]

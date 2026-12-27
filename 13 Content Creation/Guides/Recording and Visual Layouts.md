---
summary: Reusable scene compositions, podcast session layouts, and media organization for content production.
status: active
tags: [content, reference, recording]
private: false
---

# Recording and Visual Layouts

## Current recording equipment

Confirmed by the user on 2026-11-13:

- **Microphone:** RØDE PodMic.
- **Audio interface:** Focusrite Scarlett Solo, 4th Gen.
- **Connected computer:** `viewfinder`.

The user reports this setup is connected. Exact PodMic variant, cabling, input routing, recording application, and successful capture have not yet been documented. Connection does not establish that the recording configuration has been verified.

### First narration check on viewfinder

1. In the chosen recording application, select the Scarlett input carrying the microphone and record it as a mono voice track.
2. Record 30–60 seconds from [[13 Content Creation/Projects/Steam Frame Video/Scripts/CH01 - Opening|CH01]], including the loudest delivery you expect to use. Adjust gain using the audio-session guidance below.
3. Listen back for clipping, background noise, plosives, and consistent voice level. Adjust placement and gain, then repeat if needed.
4. Check that the voice is centered in playback and that system/game sound is recorded separately when needed.
5. Save the recording application's name, selected input/channel, session settings, mic placement, and gain setting once a test sounds good.

Recording verification: pending. Headphones, stand/arm, camera, lighting, and storage remain undocumented.

## Video scenes

Use a consistent landscape canvas, margins, type scale, and restrained accent color. Choose resolution and frame rate after a capture test; prioritize readable evidence and reliable recording. Keep essential labels away from player controls and caption areas. These are proposed layouts, not installed OBS scenes.

| Scene | Composition | Use | Check |
|---|---|---|---|
| Host | Eye-level medium shot; room for a short lower third | Opening, transitions, conclusion | Face lighting, clean background, eye line |
| Evidence | Source or spec excerpt fills frame; brief source/date label | Supporting a specific claim | Crop and enlarge relevant text; do not show an unreadable whole page |
| Demonstration | Gameplay/capture fills frame; small test-condition label | Explaining behavior | Frame pacing, capture settings, private overlays |
| Comparison | Matching panels with shared units and legend | Results and tradeoffs | Same settings where possible; differences disclosed |
| Physical detail | Overhead or close-up; hands/object centered | Fit, controls, ports, setup | Focus and lighting; no unsupported inference about internal design |
| Diagram | One concept per screen; arrows and labels revealed in order | Streaming path, compatibility layers | Narration explains the visual for audio-only listeners |
| Chapter card | Short question/title plus chapter number | Major transitions | Brief duration; no repeated long intro |
| Verdict | Host or simple audience/use-case table | Synthesis | No new central evidence introduced here |

Optional face camera should not obscure the evidence. Avoid decorating every scene with borders and moving elements. Change the visual when the explanation needs it rather than on an arbitrary timer.

## Audio session

Suggested track order: host mic → guest mics → system/game audio → remote backup → music → effects → master. Keep original recordings untouched; edit copies or use non-destructive projects.

For video, 48 kHz is a practical session starting point; use 24-bit recording when supported. Set mic gain with headroom during the loudest expected speech; an initial peak range around −12 to −6 dBFS is a working target, not a delivery specification. Match project and recording settings and check sync over a longer test.

Edit speech first, then add other sound beneath it. Measure integrated loudness and true peak on the final export, record the results, and compare them with the current destination's delivery guidance. Keep a high-quality master and make destination-specific exports from it.

## Podcast layouts

| Format | Session arrangement | Editorial structure |
|---|---|---|
| Solo | One close mic, outline in eye line, room tone | Hook → question → three evidence-led segments → takeaway |
| Interview | Separate local tracks where feasible; shared call backup | Guest context → experience → examples → challenge → practical takeaway |
| Discussion | Separate host/guest tracks; moderator and speaker order | Shared question → positions → evidence → disagreement → synthesis |
| Video podcast | Matching eye lines and framing; individual shots plus two-up view | Use close-ups for speaker changes; show evidence full frame |

Confirm guests understand the recording and intended publication. For remote sessions, have each speaker record a short test and provide a backup plan for dropouts. Speak URLs and visual references in a way that still makes sense without the video.

## Media folder layout

Keep large media in your chosen working storage; put its location and backup location in the KB project brief. Do not place raw recordings in the vault by default.

```text
steam-frame-deep-dive/
  00-admin/          brief, schedule, releases, disclosures
  01-research/       sources, excerpts, claim ledger
  02-script/         dated script versions, narration, pickups
  03-media/
    camera/
    microphone/
    gameplay/
    b-roll/
    graphics/
  04-project/        editor and audio session files
  05-exports/        review copies, master, delivery versions
  06-publish/        thumbnail, description, chapters, captions
  07-archive/        final manifest and retrospective
```

Example take name: `sf_ch04_streaming_take03_2026-11-13.mkv`. Keep chapter and take IDs consistent with the script. Choose a recording container and recovery workflow supported by your capture/editor setup; verify import before the real session.

## Related

- [[13 Content Creation/Content Creation Index|Content Production Index]]
- [[10 Hobbies/Streaming Setup|Streaming Setup]]
- [[13 Content Creation/Guides/Content Production Workflow|Content Production Workflow]]

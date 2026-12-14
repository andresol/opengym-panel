## 1.1.36-community.1 — display and media reliability

- Retry failed still illustrations after 2, 5 and 15 seconds. Tap to retry after that.
- Keep rest deadlines while asleep. Avoid repeated control layout and unchanged clock writes.
- Show aggregate performance counters in local diagnostics. No workout command retries.

# Changelog

## Session companion 1.2.2 — choose a planned workout

A date with several routines in OpenGym 1.4.7 shows a choice on the panel.
Only the selected routine starts and saves; the date pick and other routines
are retained. Existing panel firmware and the plan engine are unchanged.

## 1.1.35-community.1 — ESPHome 2026.11.2

- Rebuild native V3 with ESPHome 2026.11.2 and the existing ESP-IDF 5.5.5
  configuration. Training behaviour is unchanged.
- Document which newer OpenGym server/app features the panel's pinned
  calculation engine does not yet support.

## 1.1.34-community.1 — Consistent exercise animation size

- Still images and animation now use the same 512 × 360 canvas, 8 px margins
  and 1:1 rendering; tapping the artwork no longer changes its scale.
- HQ GIF/MP4 conversion retains the existing movement duration and frame count,
  uses Lanczos resizing and avoids enlarging a 320 × 224 animation.
- The HQ route is opt-in; older firmware retains its compatible media routes.
- PSRAM/cache reclamation and packed-transfer limits bound the larger frames.


## 1.1.33-community.2 — English by default

- New community installations default to English across setup, firmware and companion.
- README screenshots now show the native English interface with example data.
- Explicit Norwegian (`--language nb`) and existing installation settings are preserved.
- No changes to set logging, workout storage or the installed maintainer panel.


## 1.1.33-community.1 — English language support

- English (`en`) touchscreen, dialogs, muscle labels and local settings page.
- English generated workout captions and built-in catalogue names in the companion.
- Norwegian (`nb`) remains the default; user-authored names, notes and workout values are unchanged.
- Language selection during installation, with matching firmware/backend settings and isolated tests.

## 1.1.32-community.1 — initial community source preview

- Extracted the existing touchscreen/session workflow into a standalone source
  distribution with fresh history and synthetic examples.
- Added private per-installation key/config generation and self-contained Docker
  service definitions, without any runtime dependency on an assistant platform.
- DHCP and authenticated browser administration are the public defaults.
- Machine-specific cable snapping is opt-in, not inherited from one home gym.
- Replaced default restricted exercise media with original placeholder artwork;
  owned-media conversion remains an explicit local option.
- Added installation, hardware, source-build, recovery, contribution and media
  documentation, public checks and synthetic firmware CI.

Baseline workout behaviour derives from the private 1.1.32 implementation:
confirmed set entry, per-profile drafts, native OpenGym 1.4.4 prescriptions,
rest/advance feedback and retained state during short outages. A stable community
release still requires an independent clean install and physical acceptance.

# Releasing Radium 2

The standard release steps for Sterling's Pebble faces were written up from the Bar Graph 2 v2.0 release
(2027-01-01), and Sterling wants every release done the same way: see
[Bar Graph 2's RELEASING.md](https://github.com/SterlingEly/BarGraph2/blob/main/docs/RELEASING.md) for the full steps
(settle the build, make the store assets, write the listing, publish on Rebble then import to the Pebble store,
then keep both stores in step). The store tools are in
[Bar Graph 2's tools/store](https://github.com/SterlingEly/BarGraph2/tree/main/tools/store); copy them into this
repo's `tools/store/` when they're needed here.

## What's particular to Radium 2

- **An update of a live app:** the store has Radium 2 2.3.1; the next public version is 2.4. Keep the UUID (`2609e817-…`) so it installs as an update, and upload the new `.pbw` and release notes to both stores.
- **Store GIFs cycle into the info views:** launch (the info circle grows in after the last lap), hold, art mode, hold (Sterling, 2026-12-12; Quick View left out). Lab: pass the tap handler to `lab_patch.py`; capture with `STEPS="L128 S T15" TAPWAIT=0.8`.
- **Permissions** (Health, Location, Internet) are all used; the listing credits Open-Meteo and CAMS for weather and air quality.
- The listing's "changes when v2.4 ships" list becomes the release notes.

## Rules that apply to every release

- Store assets are made only from the final build, after the peer review's fixes land.
- The public version moves only on a store release; the build table in `PROJECT_CONTEXT.md` records the store build.
- Store GIFs (Sterling, 2027-01-01): "start with 1 frame of the end state, then do the intro animation, then hold for
  a while before repeating." Every shot shows 8:40 AM, Wed Sep 30.
- Both stores are updated separately: each release and each listing change goes to Rebble and to the Pebble store.
- If Rebble's publish button shows an error, check the app list before pressing it again (for Bar Graph 2 the first
  press had created the app, and the retry failed with "UUID already exists").

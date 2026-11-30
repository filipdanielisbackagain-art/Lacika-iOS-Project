# Contributing

Lacika is an evidence-led OS research effort. Contributions should improve reproducibility and technical understanding, including when an experiment fails.

## Evidence and reporting

- Separate **documented fact**, **project observation**, **upstream claim**, **inference**, and **unknown**.
- Cite primary sources near claims. Record access date for changing project/device information.
- A verification report names the exact XT2135 SKU, hardware/software revision, bootloader state, host tools, source revision, procedure, expected result, actual result, logs, and hashes. “Builds” and “boots” are separate results.
- Never mark a feature experimentally verified without a reproducible test on the named device. Attribute reports from other projects rather than adopting them as Lacika results.
- Correct contradictions explicitly; do not silently overwrite prior results.

## Changes and boundaries

- Keep the source tree organized and use focused Markdown. Put detailed experiment logs in the matching `research/` topic.
- Do not add Apple or vendor firmware, proprietary binaries, copyrighted assets, signing keys, or private API dumps. Do not make or publish purported flashable images without a tested, lawful and reviewed process.
- Do not present a launcher, themed Android build, mock UI, simulator screenshot, or synthetic log as iOS compatibility.
- Preserve device recoverability. Any future device experiment needs a written risk/rollback plan, a spare device, and a verified stock recovery path.
- Keep licenses and notices with any permitted third-party code. See [LICENSE-NOTICE.md](LICENSE-NOTICE.md).

## Pull requests

Use a concise imperative title, explain the question and evidence, link sources, identify assumptions, and state what remains untested. Documentation-only changes should say so. No test is implied by a documentation change. If a check is run, include the exact command and result; do not claim checks that were not run.

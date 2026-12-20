## Current homepage film

Both homepages use the original Dunewood landscape rendered from `assets-source/hero/landscape.cpp`. The 15-second H.264 loop and its opening frame are stored as `assets/visuals/dunes.mp4` and `dunes.webp`. No stock footage is part of this film.

## Approach animation

The Approach section uses `assets/visuals/rings.mp4` and `rings.webp` in both languages. Regenerate the 10-second loop and poster using `bash assets-source/approach/render.sh` with clang++ and FFmpeg. The original ring geometry and lighting are in `rings.cpp`.

# Media shortlist
The following Pexels assets were found on 18 Dec 2026:
- Haarlem-16 — Krish, aerial historic windmill and canal, 33s, 4K. https://www.pexels.com/video/haarlem-16-27401726/
- Haarlem-09 — Krish, canal with boats and street activity, 12s, 4K. https://www.pexels.com/video/haarlem-09-27401721/
- Haarlem-10 — Krish, windmill and canals aerial. https://www.pexels.com/video/haarlem-10-27401725/

Use the canal clip as a short visual anchor for Dutch roots, not an acquisition asset. Review actual footage before selection. Secondary: https://www.pexels.com/search/videos/workshop/ (look for non-identifiable operating-business footage). License: https://www.pexels.com/license/ — check current restrictions and individual asset rights, retain creator/source details and avoid implied endorsement. No stock videos or photographs are bundled, and no footage is used by default. Once selected, download from provider, transcode for web, generate poster and place in assets/media. Set local paths in site.js. For example, with FFmpeg: ffmpeg -i input.mp4 -t 10 -an -vf scale=1280:-2 -c:v libx264 -crf 26 -movflags +faststart hero.mp4 . Inspect filesize, crop and quality.

## Published and archived footage/stills (added 18 Dec 2026)
- 02-windmill-canal (.mp4/.webp) — retired hero loop. Confirm which Pexels clip it is and keep creator/source details here.
- assets-source/unused-media/business/04-precision-work (.mp4/.webp) — archived former Approach loop. Source and licence to be recorded before reuse.
- assets-source/unused-media/business/05-workshop-lathe (.webp/.mp4) — unused; replaced by owner and partner information. Source and licence to be recorded if reused.
- assets-source/unused-media/03-downtown-street.webp — not used (low resolution, legible shop names).
- assets-source/unused-media/LUV02016.jpg — not used (personal photo, third-party brands visible).

## Project identity assets (20 Dec 2026)
- assets/visuals/kosmograd-logo.png — earlier amber colony insignia generated with ChatGPT Images (20 Dec 2026).
- assets/projects/kosmograd-amber.png — earlier 256 px colony icon.
- assets/visuals/kosmograd-beacon.png — approved Beacon refinement generated with ChatGPT Images.
- assets/projects/kosmograd-beacon.png — 256 px copy used on the English and Dutch homepages.
- assets/projects/kosmograd.svg — earlier vector modernization of the founder’s orbital insignia, retained as an alternate.
- assets/projects/kosmograd.png — legacy pixel-art mark, copied from the founder’s project-moon/marketing/other/branding/pfp_candidates/pfp_logo.png.
- assets/projects/devboard.png — cropped from the founder’s portfolio-2026/assets/images/devboard/social/devboard-poster-hero.png, preserving the existing DevBoard mark.
- Quiet geometry in forest and sand.png — supplied Dunewood artwork used on the criteria page.

## Editorial artwork and independent project previews (20 Dec 2026)
- assets/visuals/From scattered blocks to seamless systems.png — supplied abstract systems artwork, Approach section.
- assets/visuals/strong-fit.webp — generated with the built-in ImageGen tool for Dunewood; abstract forest, sage and sand geometric shapes aligned on a common foundation, no text. Used on the acquisition criteria page.
- assets/projects/devboard-preview.webp — resized copy of the founder’s existing portfolio-2026/assets/images/devboard/mockups/mockup-notes-to-canvas.png.
- assets/projects/kosmograd-preview.webp — still frame (2 seconds) from the founder’s project-moon/marketing/reusable_videos/landscape/base_walk.mp4. Earlier 3D development footage; not a new game capture.

These project visuals substantiate independent development work, not Dunewood acquisitions or customer endorsements.

- assets/founder/founder-portrait.webp — founder-supplied original film-style photograph (R1-06104-0036 copy.webp); displayed with a CSS crop on both homepages. Previous founder.jpeg retained in assets-source/unused-media/founder/.

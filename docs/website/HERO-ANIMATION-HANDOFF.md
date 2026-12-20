# Optional hero illustration — next session

## Objective

Explore a restrained CSS-animated version of Dunewood's primary abstract illustration. Keep the design elegant and editorial, not a generic animated SaaS hero. The current English and Dutch homepages use a Haarlem video; the opportunities heroes use the static geometric illustration. Do not replace the homepage video until an alternative has been visualised and approved.

## References

- `Dunewood-Developer-Pack/assets/visuals/Quiet geometry in forest and sand.png` — primary visual reference: dune, circle and layered steps.
- `Dunewood-Developer-Pack/assets/visuals/From scattered blocks to seamless systems.png` — visual metaphor for improvement.
- `Dunewood-Developer-Pack/assets/visuals/strong-fit.webp` — matching artwork.
- `Dunewood-Developer-Pack/styles.css` — typography, palette, reveal effects and visual proportions.
- `Dunewood-Developer-Pack/index.html`, `opportunities.html`, `nl/index.html`, `nl/opportunities.html`.

## Prompt for a new session (e.g. Astra 6.3 if available)

Prototype a deliberately quiet, premium CSS animation using the existing Dunewood abstract hero artwork as a reference. Reconstruct the few core geometric shapes with HTML/CSS (or layered inline vector shapes if needed) so they can animate individually. Use forest #354231, sand #E7DDC9, ivory #F7F5EF and muted sage. Preserve the existing hero sizing, typography, and content.

Try a subtle visual metaphor: separated forms align into a coherent, balanced structure over 2–3 seconds, then settle. If there is a loop, keep it extremely slow and nearly imperceptible. No bouncy easing, gradients, flashy particles or scroll-jacking. Use transform and opacity where possible for inexpensive motion. Provide a static still and respect prefers-reduced-motion, no JS and slow devices. Avoid continuously animating decorative content without a way to pause if it is persistent.

Start by making a prototype outside the public deployment folder, with desktop and mobile previews and 2–3 motion alternatives. Preserve the existing homepage video until I choose between it and the animated version. Consider whether the illustration belongs on the opportunities hero rather than replacing the Haarlem video; the brand should not lose its local identity. Ensure both EN and NL variants remain visually consistent. Review at 360, 768 and 1440 widths, in both languages, with reduced motion and keyboard navigation.

Do not change any business copy, sourcing thesis, or unrelated files. Deliver a recommendation with the visual reasoning and implementation options before replacing the hero.

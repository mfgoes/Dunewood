# Dunewood website

This directory is the public site deployment root. The static site needs no dependencies or build step.

- English: `index.html`, `opportunities.html`.
- Dutch: `nl/index.html`, `nl/opportunities.html`.
- Shared styling and interactions: `styles.css`, `site.js`.
- Assets: `assets/brand/`, `assets/fonts/`, `assets/founder/`, `assets/projects/`, `assets/visuals/`.
- EN/NL switches are standard links; JavaScript preserves the current section anchor when switching.
- Keep translated page IDs, equivalent internal links, and contact actions in sync. The video and poster paths in each homepage are relative to that page.
- Contact sections use the confirmed founder-supplied Google Calendar and LinkedIn links. An email can be set optionally in `site.js`.

Preview: run `python3 -m http.server 8000` from this directory and open http://localhost:8000/.

Development brief, media sources, and private business documents are in the project-level `docs/` folder, outside this deployment directory. Before launch, complete domain/identity, media rights and content review, validate booking availability, and test desktop/mobile in both languages. The site currently includes noindex.

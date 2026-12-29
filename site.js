// Set only a confirmed contact address.
const config = { email: "" };
const contact = document.querySelector("#contact-link");
if (config.email && contact) {
  contact.href = "mailto:" + config.email; contact.hidden = false;
}

// Keep the poster when motion or data saving is requested. Only load on playback.
for (const section of document.querySelectorAll("[data-film]")) {
  const film = section.querySelector("video");
  const button = section.querySelector(".film-toggle");
  const motion = matchMedia("(prefers-reduced-motion: reduce)");
  let requested = !motion.matches && !navigator.connection?.saveData;
  let visible = true;
  function syncButton() {
    button.classList.toggle("playing", !film.paused);
    button.setAttribute("aria-label", film.paused ? button.dataset.play : button.dataset.pause);
  }
  function updatePlayback() {
    if (!requested || !visible || document.hidden) {
      film.pause();
      return;
    }
    if (!film.src) film.src = film.dataset.src;
    film.muted = true;
    film.play().catch(syncButton);
  }
  button.hidden = false;
  button.addEventListener("click", () => {
    requested = film.paused;
    updatePlayback();
  });
  film.addEventListener("play", syncButton);
  film.addEventListener("pause", syncButton);
  film.addEventListener("error", () => { button.hidden = true; });
  motion.addEventListener("change", event => {
    if (event.matches) { requested = false; updatePlayback(); }
  });
  document.addEventListener("visibilitychange", updatePlayback);
  if ("IntersectionObserver" in window) {
    new IntersectionObserver(([entry]) => {
      visible = entry.isIntersecting;
      updatePlayback();
    }).observe(film);
  } else updatePlayback();
}

// Scroll reveals and header state
const header = document.querySelector(".masthead");
addEventListener("scroll", () => header.classList.toggle("scrolled", scrollY > 8), {passive: true});
const targets = document.querySelectorAll(".reveal");
if ("IntersectionObserver" in window && document.documentElement.classList.contains("js")) {
  const io = new IntersectionObserver(es => es.forEach(e => { if (e.isIntersecting) { e.target.classList.add("in"); io.unobserve(e.target); } }), {threshold: .15, rootMargin: "0px 0px -6% 0px"});
  targets.forEach(t => io.observe(t));
} else targets.forEach(t => t.classList.add("in"));


// Real language links work without JavaScript; preserve the corresponding section
// when switching language. Both language versions use identical section IDs.
for (const link of document.querySelectorAll("[data-language-link]")) {
  const updateLink = () => {
    const target = new URL(link.href);
    target.hash = location.hash;
    link.href = target.href;
  };
  updateLink();
  addEventListener("hashchange", updateLink);
}

// Keep the contact action visible on compact screens; disclose secondary navigation.
const menuButton = document.querySelector(".menu-toggle");
const menuPanel = document.querySelector(".nav-panel");
if (header && menuButton && menuPanel) {
  const compact = matchMedia("(max-width: 1000px)");
  function setMenu(open, restoreFocus = false) {
    header.classList.toggle("menu-open", open);
    menuButton.setAttribute("aria-expanded", String(open));
    if (restoreFocus && compact.matches) menuButton.focus();
  }
  header.classList.add("menu-ready");
  menuButton.hidden = false;
  menuButton.addEventListener("click", () => {
    const open = menuButton.getAttribute("aria-expanded") !== "true";
    setMenu(open);
    if (open) menuPanel.querySelector("a")?.focus();
  });
  header.addEventListener("click", event => {
    if (event.target.closest("a")) setMenu(false);
  });
  document.addEventListener("click", event => {
    if (!header.contains(event.target)) setMenu(false);
  });
  document.addEventListener("keydown", event => {
    if (event.key === "Escape" && header.classList.contains("menu-open")) {
      setMenu(false, true);
    }
  });
  header.addEventListener("focusout", event => {
    if (event.relatedTarget && !header.contains(event.relatedTarget)) setMenu(false);
  });
  compact.addEventListener("change", () => setMenu(false));
}

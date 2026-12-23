(function () {
  function normalizePath(path) {
    return path.replace(/^\.?\/?/, "");
  }

  function setupPostTopBar(type) {
    const header = document.querySelector(".post-header");
    if (!header) {
      return;
    }

    const bar = document.createElement("div");
    bar.className = "post-topbar";
    bar.classList.add(type === "blog" ? "post-theme-blog" : "post-theme-news");

    const back = document.createElement("a");
    back.className = "post-back-top";
    back.href = "../news-blogs.html";
    back.textContent = "< BLOG";

    const tag = document.createElement("span");
    tag.className = `post-top-tag post-top-tag-${type}`;
    tag.textContent = type === "news" ? "noticia" : "blog";

    bar.appendChild(back);
    bar.appendChild(tag);
    header.insertBefore(bar, header.firstChild);

    const title = header.querySelector(".post-title");
    const subtitle = header.querySelector(".post-subtitle");
    const meta = header.querySelector(".post-meta");

    if (meta && title) {
      header.appendChild(meta);
      header.appendChild(title);
      if (subtitle) {
        header.appendChild(subtitle);
      }
    }
  }

  function enrichContentIfNeeded(type) {
    const main = document.querySelector(".post-main");
    if (!main) {
      return;
    }

    main.querySelectorAll(".post-back").forEach(node => node.remove());

    const paragraphs = main.querySelectorAll("p");
    const needsMoreText = paragraphs.length < 4;

    if (needsMoreText) {
      const extra = document.createElement("p");
      if (type === "news") {
        extra.textContent = "El equipo continuará monitorizando el impacto de esta novedad durante las próximas semanas para ajustar equilibrio, rendimiento y accesibilidad en función del feedback de la comunidad.";
      } else {
        extra.textContent = "Seguiremos compartiendo decisiones internas y aprendizajes de producción para que podáis entender cómo evolucionan nuestros proyectos desde dentro del estudio.";
      }
      main.appendChild(extra);
    }

    main.querySelectorAll(".post-single-image").forEach((img, idx) => {
      if (!img.classList.contains("post-inline-image")) {
        img.classList.add("post-inline-image");
        img.classList.add(idx % 2 === 0 ? "post-inline-left" : "post-inline-right");
      }
    });
  }

  function detectTypeFromFeed() {
    const current = normalizePath(window.location.pathname.split("/").slice(-2).join("/"));

    fetch("../news-blogs_data/news-blogs.xml")
      .then(response => response.text())
      .then(text => {
        const parser = new DOMParser();
        const xml = parser.parseFromString(text, "application/xml");
        const items = Array.from(xml.querySelectorAll("item"));

        let type = "news";
        items.forEach(item => {
          const link = normalizePath(item.querySelector("link")?.textContent || "");
          if (link.endsWith(current) || current.endsWith(link.split("/").slice(-2).join("/"))) {
            type = item.getAttribute("type") || "news";
          }
        });

        setupPostTopBar(type);
        enrichContentIfNeeded(type);
      })
      .catch(() => {
        setupPostTopBar("news");
        enrichContentIfNeeded("news");
      });
  }

  document.addEventListener("DOMContentLoaded", detectTypeFromFeed);
})();

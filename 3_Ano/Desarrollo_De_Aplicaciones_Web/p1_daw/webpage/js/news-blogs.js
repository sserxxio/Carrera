document.addEventListener("DOMContentLoaded", () => {
  const container = document.querySelector(".news-list");
  const searchInput = document.querySelector("#search-input");
  const scrollTopBtn = document.querySelector("#scroll-top-btn");
  const footer = document.querySelector("footer");

  if (!container || !searchInput || !scrollTopBtn) {
    return;
  }

  function renderItem(item) {
    const type = item.getAttribute("type") || "news";
    const visibleType = type === "news" ? "noticia" : "blog";
    const title = item.querySelector("title")?.textContent || "";
    const link = item.querySelector("link")?.textContent || "#";
    const image = item.querySelector("image")?.textContent || "";
    const alt = item.querySelector("alt")?.textContent || "";
    const date = item.querySelector("date")?.textContent || "";
    const excerpt = (item.querySelector("excerpt")?.textContent || "").trim();

    const article = document.createElement("article");
    article.className = `news-item ${type}`;
    article.innerHTML = `
      <img src="${image}" alt="${alt}">
      <div class="news-content">
        <div class="news-header">
          <h2 class="news-title"><a href="${link}">${title}</a></h2>
          <span class="news-tag news-tag-${type}">${visibleType}</span>
        </div>
        <time class="news-date">${date}</time>
        <p class="news-excerpt">${excerpt}</p>
      </div>
    `;
    container.appendChild(article);
  }

  function filterByTitle(query) {
    const normalizedQuery = String(query || "").trim().toLowerCase();
    const cards = container.querySelectorAll(".news-item");

    cards.forEach(card => {
      const titleText = card.querySelector(".news-title")?.textContent?.toLowerCase() || "";
      card.style.display = titleText.includes(normalizedQuery) ? "" : "none";
    });
  }

  function toggleScrollTopBtn() {
    const baseBottom = 18;
    let dynamicBottom = baseBottom;

    if (footer) {
      const footerRect = footer.getBoundingClientRect();
      const overlap = window.innerHeight - footerRect.top;
      if (overlap > 0) {
        dynamicBottom = baseBottom + overlap + 10;
      }
    }

    scrollTopBtn.style.bottom = `${dynamicBottom}px`;

    if (window.scrollY > 220) {
      scrollTopBtn.classList.add("visible");
    } else {
      scrollTopBtn.classList.remove("visible");
    }
  }

  function smoothScrollTop() {
    if (window.jQuery) {
      window.jQuery("html, body").stop(true).animate({ scrollTop: 0 }, 420, "swing");
    } else {
      window.scrollTo({ top: 0, behavior: "smooth" });
    }
  }

  function setupDataLoad() {
    if (window.jQuery) {
      window.jQuery.get("../news-blogs/news-blogs_data/news-blogs.xml", data => {
        const items = data.querySelectorAll ? data.querySelectorAll("item") : [];
        items.forEach(renderItem);
        filterByTitle(searchInput.value);
      });
      return;
    }

    fetch("../news-blogs/news-blogs_data/news-blogs.xml")
      .then(response => response.text())
      .then(text => {
        const parser = new DOMParser();
        const xml = parser.parseFromString(text, "application/xml");
        xml.querySelectorAll("item").forEach(renderItem);
        filterByTitle(searchInput.value);
      });
  }

  searchInput.addEventListener("input", event => filterByTitle(event.target.value));
  scrollTopBtn.addEventListener("click", smoothScrollTop);
  window.addEventListener("scroll", toggleScrollTopBtn);
  window.addEventListener("resize", toggleScrollTopBtn);

  setupDataLoad();
  toggleScrollTopBtn();
});
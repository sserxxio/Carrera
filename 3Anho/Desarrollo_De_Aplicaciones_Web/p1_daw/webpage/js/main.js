let allCards = [];

const DEFAULT_FEATURED_ITEMS = [
  {
    title: "Nuevo DLC Party Jam Jam Jam",
    desc: "Mas modos cooperativos y retos semanales.",
    link: "news-blogs/news-blogs_entries/2026-03-04-party-jam-jam-jam.html",
    image: "news-blogs/news-blogs_media/image2.png",
    alt: "Party Jam Jam Jam"
  },
  {
    title: "Daughter Earth supera el millon de jugadores",
    desc: "La comunidad impulsa el mejor arranque del estudio.",
    link: "news-blogs/news-blogs_entries/2026-03-01-million-jugadores.html",
    image: "main/main_media/DaughterEarth.jpeg",
    alt: "Daughter Earth"
  },
  {
    title: "Actualizacion 1.2 de TempusQubit",
    desc: "Modo contrarreloj y mejoras de rendimiento.",
    link: "news-blogs/news-blogs_entries/2026-02-22-tempusqubit-1-2.html",
    image: "main/main_media/Videojuegos.jpg",
    alt: "TempusQubit"
  },
  {
    title: "Detras del desarrollo de Party Jam",
    desc: "El proceso creativo y tecnico del equipo.",
    link: "news-blogs/news-blogs_entries/2026-03-03-detras-party-jam.html",
    image: "news-blogs/news-blogs_media/image2.png",
    alt: "Detras de Party Jam"
  },
  {
    title: "FAQ tecnica de invierno",
    desc: "Respuestas sobre rendimiento y soporte.",
    link: "news-blogs/news-blogs_entries/2026-02-10-faq-tecnica-invierno.html",
    image: "main/main_media/Cafe.jpeg",
    alt: "FAQ tecnica"
  },
  {
    title: "Celtaiga en Indie Dev Iberia 2026",
    desc: "Demos, charlas y actividades de comunidad.",
    link: "news-blogs/news-blogs_entries/2026-02-07-indie-dev-iberia.html",
    image: "news-blogs_media/imagen1.png",
    alt: "Indie Dev Iberia"
  },
  {
    title: "Mamooth: El Mundo Anti-Negativo",
    desc: "Nuevo mundo, misiones extra y desafios semanales.",
    link: "news-blogs/news-blogs_entries/2026-02-24-mamooth-anti-negativo.html",
    image: "news-blogs_media/imagen1.png",
    alt: "Mamooth"
  },
  {
    title: "Arte sonoro en Celtaiga",
    desc: "Como construimos atmosferas que cuentan historias.",
    link: "news-blogs/news-blogs_entries/2026-02-15-arte-sonoro.html",
    image: "main/main_media/Cafe.jpeg",
    alt: "Arte sonoro"
  },
  {
    title: "Del boceto a la pantalla",
    desc: "De la idea visual al entorno jugable final.",
    link: "news-blogs/news-blogs_entries/2026-02-26-boceto-a-pantalla.html",
    image: "main/main_media/Videojuegos.jpg",
    alt: "Del boceto a la pantalla"
  }
];

function getItemsPerSlide() {
  const width = window.innerWidth;

  if (width < 300) return 1;
  if (width < 990) return 2;
  if (width < 1300) return 3;
  if (width < 1600) return 4;
  return 5;
}

function buildCard(item) {
  const link = document.createElement("a");
  link.className = "card-link";
  link.href = item.link;

  const card = document.createElement("div");
  card.className = "card";

  const image = document.createElement("img");
  image.src = item.image;
  image.alt = item.alt || item.title;
  image.width = 100;

  const title = document.createElement("h3");
  title.className = "titulo";
  title.textContent = item.title;

  const desc = document.createElement("p");
  desc.className = "desc";
  desc.textContent = item.desc;

  card.appendChild(image);
  card.appendChild(title);
  
  const width = window.innerWidth;
  if (width >= 900){
    card.appendChild(desc);
  } 
  link.appendChild(card);

  return link;
}

function rebuildCarousel() {

  const indicators = document.querySelector(".carousel-indicators");
  const carrusel = document.querySelector(".carousel-inner");

  if (!carrusel || !allCards.length) return;

  const itemsPerSlide = getItemsPerSlide();

  //Limpiar todo por si acaso
  carrusel.innerHTML = "";
  indicators.innerHTML = "";

  let slideIndex = 0;
  for (let i = 0; i < allCards.length; i += itemsPerSlide) {
    
    //Crear nuevo slide
    let slide = document.createElement("div");
    slide.className = "carousel-item";
    let  linea = document.createElement("div");
    linea.className = "carruselLinea";

    if (i === 0) {
      slide.classList.add("active");
    }

    //Meter el boton de abajo
    let button = document.createElement("button");
    button.type = "button";
    button.setAttribute("data-bs-target", "#carouselExample");
    button.setAttribute("data-bs-slide-to", slideIndex);

    if (slideIndex === 0) {
      button.classList.add("active");
      button.setAttribute("aria-current", "true");
    }

    button.setAttribute("aria-label", `Slide ${slideIndex + 1}`);

    indicators.appendChild(button);
    slideIndex++;
    
    //Meter las cards
    const group = allCards.slice(i, i + itemsPerSlide);
    group.forEach(card => linea.appendChild(card));

    slide.appendChild(linea);
    carrusel.appendChild(slide);
  }
}

function initFeaturedNews() {
  const staticCards = Array.from(document.querySelectorAll(".card-link"));

  const applyFallback = () => {
    if (staticCards.length) {
      allCards = staticCards;
    } else {
      allCards = DEFAULT_FEATURED_ITEMS.map(buildCard);
    }
    rebuildCarousel();
  };

  fetch("main/main_data/featured-news.json")
    .then(response => {
      if (!response.ok) {
        throw new Error("No se pudo cargar el JSON de destacados");
      }
      return response.json();
    })
    .then(data => {
      const items = Array.isArray(data.items) ? data.items : [];
      if (!items.length) {
        applyFallback();
        return;
      }

      allCards = items.map(buildCard);
      rebuildCarousel();
    })
    .catch(() => {
      // Fallback por si hay problema de red/ruta.
      applyFallback();
    });
}

window.addEventListener("load", initFeaturedNews);
window.addEventListener("resize", () => {
  initFeaturedNews();
  rebuildCarousel();
});
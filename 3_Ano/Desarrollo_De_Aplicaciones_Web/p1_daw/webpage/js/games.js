const cards = document.querySelectorAll(".popup-trigger");
const overlay = document.getElementById("overlay");
const popups = document.querySelectorAll(".popup");
const cerrarBtns = document.querySelectorAll(".cerrar-popup");


//SVGs de las plataformas
const platformSVGs = {
    nintendo: `<svg viewBox="0 0 32 32" xmlns="http://www.w3.org/2000/svg"><path d="M18.901 32h4.901c4.5 0 8.198-3.698 8.198-8.198v-15.604c0-4.5-3.698-8.198-8.198-8.198h-5c-0.099 0-0.203 0.099-0.203 0.198v31.604c0 0.099 0.099 0.198 0.302 0.198zM25 14.401c1.802 0 3.198 1.5 3.198 3.198 0 1.802-1.5 3.198-3.198 3.198-1.802 0-3.198-1.396-3.198-3.198-0.104-1.797 1.396-3.198 3.198-3.198zM15.198 0h-7c-4.5 0-8.198 3.698-8.198 8.198v15.604c0 4.5 3.698 8.198 8.198 8.198h7c0.099 0 0.203-0.099 0.203-0.198v-31.604c0-0.099-0.099-0.198-0.203-0.198zM12.901 29.401h-4.703c-3.099 0-5.599-2.5-5.599-5.599v-15.604c0-3.099 2.5-5.599 5.599-5.599h4.604zM5 9.599c0 1.698 1.302 3 3 3s3-1.302 3-3c0-1.698-1.302-3-3-3s-3 1.302-3 3z"/></svg>`,
    steam: `<svg viewBox="0 0 32 32" xmlns="http://www.w3.org/2000/svg"><path d="M18.102 12.129c0-0 0-0 0-0.001 0-1.564 1.268-2.831 2.831-2.831s2.831 1.268 2.831 2.831c0 1.564-1.267 2.831-2.831 2.831-0 0-0 0-0.001 0h0c-0 0-0 0-0.001 0-1.563 0-2.83-1.267-2.83-2.83 0-0 0-0 0-0.001v0zM24.691 12.135c0-2.081-1.687-3.768-3.768-3.768s-3.768 1.687-3.768 3.768c0 2.081 1.687 3.768 3.768 3.768v0c2.080-0.003 3.765-1.688 3.768-3.767v-0zM10.427 23.76l-1.841-0.762c0.524 1.078 1.611 1.808 2.868 1.808 1.317 0 2.448-0.801 2.93-1.943l0.008-0.021c0.155-0.362 0.246-0.784 0.246-1.226 0-1.757-1.424-3.181-3.181-3.181-0.405 0-0.792 0.076-1.148 0.213l0.022-0.007 1.903 0.787c0.852 0.364 1.439 1.196 1.439 2.164 0 1.296-1.051 2.347-2.347 2.347-0.324 0-0.632-0.066-0.913-0.184l0.015 0.006zM15.974 1.004c-7.857 0.001-14.301 6.046-14.938 13.738l-0.004 0.054 8.038 3.322c0.668-0.462 1.495-0.737 2.387-0.737 0.001 0 0.002 0 0.002 0h-0c0.079 0 0.156 0.005 0.235 0.008l3.575-5.176v-0.074c0.003-3.12 2.533-5.648 5.653-5.648 3.122 0 5.653 2.531 5.653 5.653s-2.531 5.653-5.653 5.653h-0.131l-5.094 3.638c0 0.065 0.005 0.131 0.005 0.199 0 0.001 0 0.002 0 0.003 0 2.342-1.899 4.241-4.241 4.241-2.047 0-3.756-1.451-4.153-3.38l-0.005-0.027-5.755-2.383c1.841 6.345 7.601 10.905 14.425 10.905 8.281 0 14.994-6.713 14.994-14.994s-6.713-14.994-14.994-14.994c-0 0-0.001 0-0.001 0h0z"/></svg>`,
    xbox: `<svg viewBox="0 0 24 24" xmlns="http://www.w3.org/2000/svg"><path d="m24 12c0-.001 0-.001 0-.002 0-3.618-1.606-6.861-4.144-9.054l-.015-.013c-1.91 1.023-3.548 2.261-4.967 3.713l-.004.004c.044.046.087.085.131.132 3.719 4.012 7.106 9.73 6.546 12.471 1.53-1.985 2.452-4.508 2.452-7.246 0-.002 0-.004 0-.006z"/><path d="m12.591 3.955c1.68-1.104 3.699-1.833 5.872-2.022l.048-.003c-1.837-1.21-4.09-1.929-6.511-1.929-2.171 0-4.207.579-5.962 1.591l.058-.031c.658.567 2.837.781 5.484 2.4.143.089.316.142.502.142.189 0 .365-.055.513-.149l-.004.002z"/><path d="m9.166 6.778c.046-.049.093-.09.138-.138-1.17-1.134-2.446-2.174-3.806-3.1l-.099-.064c-.302-.221-.681-.354-1.091-.354-.146 0-.288.017-.425.049l.013-.002c-2.398 2.198-3.896 5.344-3.896 8.84 0 2.909 1.037 5.576 2.762 7.651l-.016-.02c-1.031-2.547 2.477-8.672 6.419-12.862z"/><path d="m12.084 9.198c-3.962 3.503-9.477 8.73-8.632 11.218 2.174 2.213 5.198 3.584 8.542 3.584 3.493 0 6.637-1.496 8.826-3.883l.008-.009c.486-2.618-4.755-7.337-8.744-10.91z"/></svg>`,
    playstation: `<svg viewBox="0 0 37.951 37.951" xmlns="http://www.w3.org/2000/svg"><path d="M13.228,26.882l-0.045,2.895c0,0-1.778,0.918-5.747,0.873C3.469,30.603-0.043,29.501,0,27.108c0.045-2.391,6.568-5.012,13.136-6.113v3.355l-6.979,1.838c0,0-1.194,1.521,0.411,1.564C10.22,27.858,13.228,26.882,13.228,26.882zM23.399,18.928c0,0,1.003,1.657,3.649,1.38c0.946-0.1,3.647-3.496,1.914-8.735c-1.731-5.239-14.321-7.354-14.321-7.354v27.033l5.792,2.482l0.091-24.46l2.874,1.195L23.399,18.928L23.399,18.928zM29.283,21.962c0,0-3.828,0.188-7.298,1.701c-0.032,0.016,0,2.852,0,2.852l8.803-2.068l3.103,1.379l-11.949,4.186v3.17c0,0,13.637-4.414,15.644-6.113C39.589,25.364,32.886,21.136,29.283,21.962z"/></svg>`
};

//URLs de las plataformas
const platformURLs = {
    nintendo: "https://www.nintendo.com/",
    steam: "https://store.steampowered.com/",
    xbox: "https://xbox.com/",
    playstation: "https://www.playstation.com/"
};

//Array de datos de todos los juegos
let allGames = [];


//Añade listener de click a la parte de juegos, unificado para mejor rendimiento -> sino sería hacer uno separado para cada cosa
document.getElementById("games").addEventListener("click", (e) => {
    //Buscamos si el click ocurrió dentro de un .popup-trigger
    const card = e.target.closest(".popup-trigger");
    
    //Si no es una card o el click fue en un link de plataforma (closest solo mira arriba en arbol)
    //Si closest lo encuentra, es una plataforma y no hacemos nada
    if (!card || e.target.closest(".platforms a")) return;

    const game = card.id;

    //Buscamos todos los popups que hay actualmente en el overlay para gestionarlos
    const allPopups = document.querySelectorAll(".popup");
    
    //Por cada popup
    allPopups.forEach(p => {
        if (p.id === game) {    //Mostramos el que coincide con el juego
            p.style.display = "grid";
            void p.offsetHeight; 
        } else {    //El resto no se renderizan
            p.style.display = "none";
        }
    });

    //Popup está activo
    overlay.classList.add("activo");
    document.body.style.overflow = "hidden";    //Congelamos scroll
});


//Añade listener de click al overlay
overlay.addEventListener("click", (e) => {
    //Buscamos si el click ocurrió dentro de un boton de cierre
    const buttonCerrar = e.target.closest(".cerrar-popup");

    //Si no es en el boton de cerrar vuelve ya
    if (!buttonCerrar) return;
    //Sino entonces cierra

    const popupsActivos = document.querySelectorAll(".popup");

    //Salen los popups activos
    popupsActivos.forEach(p => p.classList.add("saliendo"));
    overlay.classList.remove("activo");

    //Tras timeout, se quita el overlay
    setTimeout(() => {
        popupsActivos.forEach(p => {
            p.style.display = "none";
            p.classList.remove("saliendo");
        });
        document.body.style.overflow = "auto";
    }, 200);
});


//Función para crear una slide del carrusel
function createCarouselSlide(game,index) {

    //Añade las plataformas de una en una
    let platforms = "";
    game.platforms.forEach(p => {
        platforms += `<a class="${p}" href="${platformURLs[p]}">${platformSVGs[p]}</a>`;
    });

    const img = `<img class="d-block w-100" src="${game.featuredData.image}" alt="${game.title}">`;

    //Texto de la slide
    const caption = `<div class="carousel-caption">
                        <a class="carousel-link" href="game.html?id=${game.id}">
                            <h5>${game.featuredData.title}</h5>
                        </a>
                        <p>${game.featuredData.description}</p>
                        <div class="platforms">${platforms}</div>
                    </div>`;

    //Crear la div y mete el contenido
    const slide = document.createElement("div");
    slide.classList.add("carousel-item");
    if(index === 0) slide.classList.add("active");  //La activa si es la primera
    slide.innerHTML = `${img}
                        ${caption}
                        `
    return slide;
}

//Función para crear el indicador del carrusel
function createCarouselIndicator(game,index) {
    const button = document.createElement("button");
    button.type = "button"; //No se usa setAttribute, propiedad directa
    button.dataset.bsTarget = "#carousel";
    button.dataset.bsSlideTo = index;
    button.setAttribute("aria-label", game.title);
    if (index === 0) {  //Si es el del indice 0, empieza activo
            button.classList.add("active");
            button.setAttribute("aria-current", "true");
    }
    return button;
}

//Función para cargar los datos del JSON y construir el carrusel y hacer la búsqueda inicial
//Usando la API de fech
function loadInitial() {
    fetch("../games/games_data/games.json")
        .then(res => res.json())
        .then(games => {
            allGames = games;
            buildCarousel(games);
            search("");
        });
}

//Función para construir el carrusel
function buildCarousel(games) {
    const featured = games.filter(g => g.featured);
    const inner = document.querySelector(".carousel-inner");
    const indicators = document.querySelector(".carousel-indicators");

    //Para cada juego featured, crea su slide e indicador
    featured.forEach((game, index) => {
        inner.appendChild(createCarouselSlide(game, index));
        indicators.appendChild(createCarouselIndicator(game,index));
    });
}

//Función para crear un artículo de juego
function createGameArticle(game, layout) {

    //Añade las plataformas a su div
    let platforms = "";
    game.platforms.forEach(p => {
        platforms += `<a class="${p}" href="${platformURLs[p]}">${platformSVGs[p]}</a>`;
    });

    //Añade párrafos de uno en uno
    let texto = "";
    game.articleParagraphs.forEach((text) => {
        texto+=(`<p>${text}</p>`);  //Conservamos etiquetas <b> que haya en el json
    });

    const img = `<img class="game-img" src="${game.image}" alt="${game.title}">`;

    //Junta toda la info
    const info = `<h2>${game.title}</h2>
                    <div class="article-text">
                        ${texto}
                    </div>
                    <div class="platforms">
                        ${platforms}
                    </div>`;

    //Creamos artículo con su id
    const article = document.createElement("article");
    article.id = game.id;

    //Le añadimos las clases
    article.classList.add(layout, "popup-trigger");
    
    //Le ponemos su layout
    if(layout === "game-left") {
        article.innerHTML = img + info;
    } else {
        article.innerHTML = info + img;

    }
    return article;

}

//Función para buscar juegos cuando se pulse el botón de búsqueda
function search(name) {
    const section = document.getElementById("games");

    //Vaciamos todos los juegos y popups
    section.innerHTML = "";
    overlay.innerHTML = "";

    //Cogemos juegos que empiecen por lo que el usuario puso en la barra
    let results = [];
    for(let game of allGames) {
        if (game.title.toLowerCase().startsWith(name.toLowerCase())) {
            results.push(game);
        }
    }

    //Si no puso nada, coge todos
    if(name.length === 0) {
        results = allGames;
    }

    //Si no encuentra, pone párrafo indicando
    if (results.length === 0) {
        section.innerHTML = "<p style='text-align: center;font-family:etna;font-size:clamp(1rem,3vw,2rem);'>No se encontraron juegos.</p>";
        return;
    }

    let layout = null;

    //Pares imagen a la izquierda, immpares a la derecha
    results.forEach((game, index) => {
        if (index%2 === 0) {
            layout = "game-left";
        } else {
            layout = "game-right";
        }

        //Crea artículo, lo añade a la sección, y le crea su popup
        const article = createGameArticle(game,layout);
        section.appendChild(article);
        overlay.appendChild(createPopup(game));

        //Timeout para que no coja el estado ya movido (para el primero)
        //Y que muestre el inicial y luego lo mueva, todo en cascada
        setTimeout(() => {
            article.classList.add("visible");
        }, 50 + index * 50)
        });
}

//Listener de ejecutar búsqueda
document.querySelector("form").addEventListener("submit", (e) => {
    //Evitamos que submit no envía los datos y recargue la página
    e.preventDefault();

    //Cogemos valor y buscamos
    const nombre = document.getElementsByName("search-txt")[0].value;
    search(nombre);
});

//Función para crear popup
function createPopup(game) {
    //Botón, título, imagen y ver más
    const button = `<button class="cerrar-popup">x</button>`
    const img = `<img class="popup-img" src="${game.popup.image}" alt="${game.title}">`;
    const title = `<h2>${game.title}</h2>`;
    const seeMore = `<a href="game.html?id=${game.id}" class="see-more">Ver más ></a>`

    //Crea popup le pone clase e id
    const popup = document.createElement("div");
    popup.classList.add("popup");
    popup.id = game.id;

    //Añadimos párrafos de uno en uno
    let texto = "";
    game.popup.textParagraphs.forEach((text) => {
        texto+=(`<p>${text}</p>`);  //Conservamos etiquetas <b> que haya en el json
    });

    //Juntamos todo
    popup.innerHTML = `
        ${button}
        ${img}
        <div class="popup-info">
            ${title}
            <div class="popup-text">
                ${texto}
            </div>
            ${seeMore}
        </div>
    `;

    return popup;
}


//Cargamos lo inicial
loadInitial();
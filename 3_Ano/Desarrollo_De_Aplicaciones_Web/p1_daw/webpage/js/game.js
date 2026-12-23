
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

//Datos del juego de la página
let game = null;

//Función que inicializa el observador
function initObservador() {
    //Tomamos los elementos a observar
    const elems = document.querySelectorAll("#trailer, #main-text h2, #text-content, #platforms, #carousel-section");

    //Creamos observador
    const observador = new IntersectionObserver(entries => {
        entries.forEach(entry => {
            if(entry.isIntersecting) {	//En cuanto ya es visible, deja de observarlo -> así no entran y salen más de 1 vez
                observador.unobserve(entry.target)
                //Si es visible le pone clase show -> activa la animación
                entry.target.classList.add("show");
            }
        })
    },
    {	//Options
        threshold: 0.1,	//Se considera visible a partir del 10%
        rootMargin: "0px",	//Margen para el threshold
        root: null //Raíz por defecto
    }
    );

    //Observa los elementos tras inicializarse
    elems.forEach(elem => {
        observador.observe(elem);
    })
}

//Promesa, para leer datos del juego
let miP = new Promise(function(resuelve, rechaza) {
    let xhttp = new XMLHttpRequest();
    
    //Usando XMLHttpRequest
    xhttp.onload = function() {
        if (this.status == 200) {
            //Si todo va bien, devolvemos el texto
            resuelve(this.responseText);
        } else {
            //Si hay error rechazamos
            rechaza("Error: " + this.status);
        }
    };

    xhttp.open("GET", "../games/games_data/games.json", true);  //Crea la petición
    xhttp.send();   //Manda la petición
});

//Si se cumple la promesa, cogemos el texto
miP.then(function loadPage(datos) {

    //Parseamos el json
    const games = JSON.parse(datos);

    //Obtenemos el id de la URL
    const gameId = new URLSearchParams(window.location.search).get('id');
    game = games.find(g => g.id === gameId);

    if (game) {

        //Fondo
        //Para darle estilo al before fijamos una variable que cogemos en el css -> sino no podríamos
        $(".background-container").css("--bg-image", `url('${game.detailPage.banner}')`);
        
        //Overlay y logo
        $(".content-overlay").css("background-color", game.detailPage.bgcolor);
        $("#hero img").attr("src", game.detailPage.logo);

        //Párrafos
        const contenedor = $("#text-content");
        contenedor.empty();
        //Los mete de 1 en 1, como elementos HTML
        game.detailPage.textParagraphs.forEach((text) => {
            contenedor.append(`<p>${text}</p>`);  //Conservamos etiquetas <b> que haya en el json
        });

        //Trailer y subtítulo
        $("#trailer video source").attr("src", game.detailPage.video);
        document.querySelector("#trailer video").load();  //Necesario para que cargue inmediatamente el nuevo vídeo y no se quede con lo que tenga en cache, la version de jquery da problemas
        $("#main-text h2").text(game.detailPage.subtitle);


        //Plataformas
        let platforms = "";
        //Añade cada plataforma al div de plataformas
        game.platforms.forEach(p => {
            platforms += `<a class="${p}" href="${platformURLs[p]}">${platformSVGs[p]}</a>`;
        });

        $("#platforms").html(platforms);

        //Carrusel
        const inner = document.querySelector(".carousel-inner");
        const indicators = document.querySelector(".carousel-indicators");
        //Va creando cada slide e indicador
        game.detailPage.images.forEach((url,index) => {
            inner.appendChild(createCarouselSlide(url,index));
            indicators.appendChild(createCarouselIndicator(index));
        });

        initObservador(); //Inicializamos el observador, una vez está todo cargado

    } else {
        //Sino indicamos que no se ha encontrado
        $("#main-text h2").text("Juego no encontrado");
    }
});

//Funcion para crear una slide de carrusel
function createCarouselSlide(url,index) {

    //Rellena la div con una imagen
    const slide = document.createElement("div");
    slide.classList.add("carousel-item");
    if(index === 0) slide.classList.add("active");  //Si es la primera la muestra
    slide.innerHTML = `<img class="d-block w-100" src="${url}" alt="${game.title}">`;
    return slide;
}

//Funcion para crear un indicador de carrusel
function createCarouselIndicator(index) {
    const button = document.createElement("button");
    button.type = "button"; //No hace falta setAttribute, propiedad directa
    button.dataset.bsTarget = "#carousel";
    button.dataset.bsSlideTo = index;
    button.setAttribute("aria-label", `Slide ${index}`);
    if (index === 0) {  //Si es el del indice 0, empieza activo
            button.classList.add("active");
            button.setAttribute("aria-current", "true");
    }
    return button;
}
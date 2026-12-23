/**
 * SISTEMA CENTRALIZADO DE LOGROS
 * Centraliza toda la lógica de tracking, notificaciones y persistencia
 * Almacena logros en localStorage para evitar repeticiones en la misma sesión
 * Muestra notificaciones en la esquina superior derecha con animación
 */

const AchievementSystem = (() => {
  // Configuración privada - Storage Keys
  const STORAGE_KEY = 'celtaiga_achievements';
  const VISITED_PAGES_KEY = 'celtaiga_visited_pages';
  const TEAM_BUTTON_CLICKS_KEY = 'celtaiga_team_button_clicks';
  const HISTORIA_VISITED_KEY = 'celtaiga_historia_visited';
  const PP_OPENED_SECTIONS_KEY = 'celtaiga_pp_opened_sections';
  const NEWSLETTER_CLOSED_KEY = 'celtaiga_newsletter_closed';

  // Configuración de páginas requeridas para Super Fan
  const REQUIRED_PAGES = [
    "index.html",
    "games/games.html",
    "news-blogs/news-blogs.html",
    "team/team.html",
    "faq/faq.html",
    "contact/contact.html",
    "pp/pp.html",
    "copyright/copyright.html"
  ];

  const achievementsDB = {
    'easter-egg': {
      id: 'easter-egg',
      name: 'Easter Egg',
      description: 'Desbloqueado al pulsar todos los botones del equipo',
      icon: '⭐'
    },
    'historiador': {
      id: 'historiador',
      name: 'Historiador',
      description: 'Desbloqueado al revisar todos los hitos de la timeline',
      icon: '📖'
    },
    'noctambulo': {
      id: 'noctambulo',
      name: 'Noctambulo',
      description: 'Desbloqueado por visitar la web de noche',
      icon: '🌙'
    },
    'super-fan': {
      id: 'super-fan',
      name: 'Super Fan',
      description: 'Desbloqueado al visitar todas las paginas principales',
      icon: '🏅'
    },
    'esto-no-es-cookie-clicker': {
      id: 'esto-no-es-cookie-clicker',
      name: 'Esto no es Cookie Clicker',
      description: 'Desbloqueado al llegar a 50 clicks en los botones del equipo',
      icon: '🍪'
    },
    'nada-mejor-que-hacer': {
      id: 'nada-mejor-que-hacer',
      name: '¿Nada mejor que hacer?',
      description: 'Desbloqueado al desplegar todas las pestanas de privacidad',
      icon: '🗂️'
    },
    'ad-blocker': {
      id: 'ad-blocker',
      name: 'Ad Blocker',
      description: 'Desbloqueado al cerrar el popup del newsletter',
      icon: '🚫'
    },
    'bienvenido-a-la-familia': {
      id: 'bienvenido-a-la-familia',
      name: 'Bienvenido a la familia',
      description: 'Desbloqueado al suscribirse completamente al newsletter',
      icon: '👋'
    },
    'verdadero-gamer': {
      id: 'verdadero-gamer',
      name: 'Verdadero gamer',
      description: 'Desbloqueado al introducir el código Konami',
      icon: '🎮',
      rarity: 'legendary'
    },
    'diablo-muuuy-buena-referencia': {
      id: 'diablo-muuuy-buena-referencia',
      name: '¡Diablo! Muuuy buena referencia',
      description: 'Desbloqueado al descubrir un rumor bovino imposible de confirmar',
      icon: '🐄',
      rarity: 'legendary'
    },
    'hadouken': {
      id: 'hadouken',
      name: 'Hadouken',
      description: 'Desbloqueado al ejecutar el input secreto en copyright',
      icon: '🌀',
      rarity: 'legendary'
    }
  };

  // Estado privado
  let unlockedAchievements = new Set();
  let initialized = false;

  /**
   * Inicializa el sistema cargando logros del localStorage
   */
  const init = () => {
    if (initialized) return;
    
    const stored = localStorage.getItem(STORAGE_KEY);
    if (stored) {
      try {
        unlockedAchievements = new Set(JSON.parse(stored));
      } catch (e) {
        console.warn('Error cargando logros:', e);
        unlockedAchievements = new Set();
      }
    }
    initialized = true;
    
    // Crear contenedor para notificaciones si no existe
    _ensureNotificationContainer();
    
    // Inicializar todos los trackers
    _initAllTrackers();
  };

  /**
   * Crea el contenedor de notificaciones si no existe
   */
  const _ensureNotificationContainer = () => {
    if (!document.getElementById('achievements-container')) {
      const container = document.createElement('div');
      container.id = 'achievements-container';
      container.className = 'achievements-container';
      document.body.appendChild(container);
    }
  };

  /**
   * Guarda los logros en localStorage
   */
  const _saveToStorage = () => {
    localStorage.setItem(STORAGE_KEY, JSON.stringify(Array.from(unlockedAchievements)));
  };

  /**
   * Muestra una notificación de logro conseguido
   */
  const _showNotification = (achievementId) => {
    const achievement = achievementsDB[achievementId];
    if (!achievement) {
      console.warn(`Logro desconocido: ${achievementId}`);
      return;
    }

    _ensureNotificationContainer();
    const container = document.getElementById('achievements-container');
    if (!container) {
      return;
    }
    const notification = document.createElement('div');
    notification.className = 'achievement-notification';
    if (achievement.rarity === 'legendary') {
      notification.classList.add('achievement-notification--legendary');
    }

    const achievementNameClass = achievement.rarity === 'legendary'
      ? 'achievement-name achievement-name-rainbow'
      : 'achievement-name';
    
    notification.innerHTML = `
      <div class="achievement-icon">${achievement.icon}</div>
      <div class="achievement-content">
        <div class="achievement-label">nuevo logro</div>
        <div class="${achievementNameClass}">${achievement.name}</div>
      </div>
    `;

    container.appendChild(notification);

    // Trigger animación de entrada
    requestAnimationFrame(() => {
      notification.classList.add('show');
    });

    // Remover después de 4 segundos
    setTimeout(() => {
      notification.classList.remove('show');
      setTimeout(() => {
        notification.remove();
      }, 500); // Tiempo de la animación de salida
    }, 4000);
  };

  /**
   * API pública: Desbloquear un logro
   * @param {string} achievementId - ID del logro a desbloquear
   * @returns {boolean} true si es nuevo, false si ya estaba desbloqueado
   */
  const unlock = (achievementId) => {
    init();
    
    if (!achievementsDB[achievementId]) {
      console.error(`Logro no existe: ${achievementId}`);
      return false;
    }

    if (unlockedAchievements.has(achievementId)) {
      return false; // Ya desbloqueado
    }

    unlockedAchievements.add(achievementId);
    _saveToStorage();
    _showNotification(achievementId);
    return true; // Nuevamente desbloqueado
  };

  /**
   * API pública: Verificar si un logro está desbloqueado
   */
  const isUnlocked = (achievementId) => {
    init();
    return unlockedAchievements.has(achievementId);
  };

  /**
   * API pública: Obtener todos los logros desbloqueados
   */
  const getUnlocked = () => {
    init();
    return Array.from(unlockedAchievements);
  };

  /**
   * API pública: Limpiar todos los logros (desarrollo/testing)
   */
  const clearAll = () => {
    unlockedAchievements.clear();
    _saveToStorage();
  };

  /**
   * API pública: Obtener información de un logro
   */
  const getInfo = (achievementId) => {
    return achievementsDB[achievementId] || null;
  };

  // ============= TRACKING FUNCTIONS =============

  /**
   * Normaliza rutas para comparación de páginas
   */
  const _normalizePath = (pathname) => {
    const clean = (pathname || "/")
      .replace(/\\/g, "/")
      .replace(/\/+/g, "/");

    if (clean === "/" || clean === "/index.html" || clean === "/webpage" || clean === "/webpage/") {
      return "index.html";
    }

    const webpageMarker = "/webpage/";
    const markerIndex = clean.indexOf(webpageMarker);
    if (markerIndex !== -1) {
      const afterWebpage = clean.slice(markerIndex + webpageMarker.length);
      return afterWebpage || "index.html";
    }

    return clean.replace(/^\/+/, "") || "index.html";
  };

  /**
   * Auxiliar para leer Set del localStorage
   */
  const _readSetFromStorage = (key) => {
    try {
      const raw = JSON.parse(localStorage.getItem(key) || "[]");
      return Array.isArray(raw) ? new Set(raw) : new Set();
    } catch (_err) {
      return new Set();
    }
  };

  /**
   * Auxiliar para guardar Set al localStorage
   */
  const _saveSetToStorage = (key, values) => {
    localStorage.setItem(key, JSON.stringify(Array.from(values)));
  };

  /**
   * Lanza confeti desde los laterales de la pantalla
   */
  const _launchSideConfetti = () => {
    const colors = ['#54bfea', '#6892D6', '#85D8CB', '#f7b801', '#f35b04', '#ffffff'];

    const createPiece = (side) => {
      const piece = document.createElement('span');
      piece.className = `side-confetti side-confetti--${side}`;
      piece.style.backgroundColor = colors[Math.floor(Math.random() * colors.length)];
      piece.style.top = `${Math.floor(Math.random() * 90) + 5}vh`;
      piece.style.setProperty('--travel-x', side === 'left' ? `${220 + Math.random() * 260}px` : `${-220 - Math.random() * 260}px`);
      piece.style.setProperty('--travel-y', `${-80 + Math.random() * 200}px`);
      piece.style.animationDuration = `${2.2 + Math.random() * 1.1}s`;
      piece.style.animationDelay = `${Math.random() * 0.3}s`;
      return piece;
    };

    const allPieces = [];
    for (let i = 0; i < 24; i += 1) {
      allPieces.push(createPiece('left'));
      allPieces.push(createPiece('right'));
    }

    allPieces.forEach(piece => {
      document.body.appendChild(piece);
      setTimeout(() => piece.remove(), 4200);
    });
  };

  /**
   * Tracker: Super Fan - Visita todas las páginas principales
   */
  const _trackSuperFan = () => {
    const currentPath = _normalizePath(window.location.pathname);
    let visitedPages = [];

    try {
      visitedPages = JSON.parse(localStorage.getItem(VISITED_PAGES_KEY) || "[]");
      if (!Array.isArray(visitedPages)) {
        visitedPages = [];
      }
    } catch (_err) {
      visitedPages = [];
    }

    const normalizedVisited = new Set(visitedPages.map(path => _normalizePath(path)));
    normalizedVisited.add(currentPath);

    localStorage.setItem(VISITED_PAGES_KEY, JSON.stringify(Array.from(normalizedVisited)));

    const completed = REQUIRED_PAGES.every(path => normalizedVisited.has(path));
    if (completed) {
      unlock("super-fan");
    }
  };

  /**
   * Tracker: Noctambulo - Visita de noche (22:00-05:59)
   */
  const _trackNoctambulo = () => {
    const hour = new Date().getHours();
    if (hour >= 22 || hour < 6) {
      unlock("noctambulo");
    }
  };

  /**
   * Tracker: Historiador - Revisa todos los hitos de la timeline
   */
  const _trackHistoriador = () => {
    const timelineRadios = Array.from(document.querySelectorAll('input[name="timeline"]'));
    if (!timelineRadios.length) {
      return;
    }

    const visitedTimeline = _readSetFromStorage(HISTORIA_VISITED_KEY);
    const targetCount = timelineRadios.length;

    timelineRadios.forEach(radio => {
      if (radio.checked) {
        visitedTimeline.add(radio.id);
      }

      radio.addEventListener("change", () => {
        if (radio.checked) {
          visitedTimeline.add(radio.id);
          _saveSetToStorage(HISTORIA_VISITED_KEY, visitedTimeline);

          if (visitedTimeline.size >= targetCount) {
            unlock("historiador");
          }
        }
      });
    });

    _saveSetToStorage(HISTORIA_VISITED_KEY, visitedTimeline);
    if (visitedTimeline.size >= targetCount) {
      unlock("historiador");
    }
  };

  /**
   * Tracker: Cookie Clicker - 50 clicks en botones del equipo
   */
  const _trackCookieClicker = () => {
    const easterToggleButtons = document.querySelectorAll(".easter-toggle");
    if (!easterToggleButtons.length) {
      return;
    }

    const pressedButtons = new Set();

    easterToggleButtons.forEach(button => {
      button.addEventListener("click", function() {
        const count = Number(localStorage.getItem(TEAM_BUTTON_CLICKS_KEY) || "0") + 1;
        localStorage.setItem(TEAM_BUTTON_CLICKS_KEY, String(count));

        if (count >= 50) {
          unlock("esto-no-es-cookie-clicker");
        }

        const member = this.getAttribute("data-member");
        
        if (!pressedButtons.has(member)) {
          pressedButtons.add(member);
          this.classList.add("is-on");
        } else {
          pressedButtons.delete(member);
          this.classList.remove("is-on");
        }

        if (pressedButtons.size === 3) {
          unlock('easter-egg');
        }
      });
    });
  };

  /**
   * Tracker: ¿Nada mejor que hacer? - Abre todas las pestañas de privacidad
   */
  const _trackPrivacyDetails = () => {
    const detailsItems = Array.from(document.querySelectorAll("#all details"));
    if (!detailsItems.length) {
      return;
    }

    const openedSet = _readSetFromStorage(PP_OPENED_SECTIONS_KEY);

    detailsItems.forEach((details, index) => {
      const id = details.closest("section")?.id || `section-${index + 1}`;

      if (details.open) {
        openedSet.add(id);
      }

      details.addEventListener("toggle", () => {
        if (details.open) {
          openedSet.add(id);
          _saveSetToStorage(PP_OPENED_SECTIONS_KEY, openedSet);

          if (openedSet.size >= detailsItems.length) {
            unlock("nada-mejor-que-hacer");
          }
        }
      });
    });

    _saveSetToStorage(PP_OPENED_SECTIONS_KEY, openedSet);
    if (openedSet.size >= detailsItems.length) {
      unlock("nada-mejor-que-hacer");
    }
  };

  /**
   * Tracker: Ad Blocker - Cierra el popup del newsletter
   */
  const _trackAdBlocker = () => {
    const popupCheckbox = document.getElementById('popup-visible');
    if (!popupCheckbox) {
      return;
    }

    popupCheckbox.addEventListener('change', () => {
      if (!popupCheckbox.checked) {
        unlock('ad-blocker');
      }
    });
  };

  /**
   * Tracker: Bienvenido a la familia - Completa suscripción newsletter
   */
  const _trackNewsletterSubscription = () => {
    const subscribeBtn = document.getElementById('subscribe-btn');
    const emailInput = document.getElementById('newsletter-email');
    const acceptCheckbox = document.getElementById('newsletter-accept');
    const newsletterForm = document.querySelector('.popup-form');
    
    if (!subscribeBtn || !emailInput || !acceptCheckbox || !newsletterForm) {
      return;
    }

    subscribeBtn.addEventListener('click', (e) => {
      // Validar que todos los campos requeridos estén completos
      if (newsletterForm.checkValidity()) {
        if (emailInput.value && acceptCheckbox.checked) {
          unlock('bienvenido-a-la-familia');
        }
      }
    });
  };

  /**
   * Tracker: Verdadero gamer - Código Konami global
   */
  const _trackKonamiCode = () => {
    const KONAMI = [
      'ArrowUp',
      'ArrowUp',
      'ArrowDown',
      'ArrowDown',
      'ArrowLeft',
      'ArrowRight',
      'ArrowLeft',
      'ArrowRight',
      'b',
      'a'
    ];

    let progress = 0;
    let timeoutId = null;

    const resetProgress = () => {
      progress = 0;
      if (timeoutId) {
        clearTimeout(timeoutId);
      }
      timeoutId = null;
    };

    document.addEventListener('keydown', event => {
      const key = event.key.length === 1 ? event.key.toLowerCase() : event.key;
      const expected = KONAMI[progress];

      if (key === expected) {
        progress += 1;
        if (timeoutId) {
          clearTimeout(timeoutId);
        }
        timeoutId = setTimeout(resetProgress, 3500);

        if (progress === KONAMI.length) {
          _launchSideConfetti();
          unlock('verdadero-gamer');
          resetProgress();
        }
        return;
      }

      progress = key === KONAMI[0] ? 1 : 0;
      if (timeoutId) {
        clearTimeout(timeoutId);
      }
      timeoutId = progress === 1 ? setTimeout(resetProgress, 3500) : null;
    });
  };

  /**
   * Flash azul de Hadouken
   */
  const _launchHadoukenFlash = () => {
    const flash = document.createElement('div');
    flash.className = 'hadouken-flash';
    document.body.appendChild(flash);
    setTimeout(() => flash.remove(), 2300);
  };

  /**
   * Partículas del Hadouken
   */
  const _launchHadoukenParticles = () => {
    const colors = ['#6892D6', '#54bfea', '#85D8CB', '#ffffff'];
    const particles = [];

    for (let i = 0; i < 34; i += 1) {
      const progress = i / 34;
      const particle = document.createElement('span');
      particle.className = 'hadouken-particle';
      particle.style.backgroundColor = colors[Math.floor(Math.random() * colors.length)];
      particle.style.left = `${-6 + progress * 112 + (Math.random() * 3 - 1.5)}vw`;
      particle.style.top = `${34 + Math.random() * 32}vh`;
      particle.style.setProperty('--hadouken-x', `${90 + Math.random() * 180}px`);
      particle.style.setProperty('--hadouken-y', `${-55 + Math.random() * 110}px`);
      particle.style.setProperty('--hadouken-wave-y', `${-20 + Math.random() * 40}px`);
      particle.style.animationDuration = `${1.2 + Math.random() * 0.6}s`;
      particle.style.animationDelay = `${progress * 0.8 + Math.random() * 0.12}s`;
      particles.push(particle);
    }

    particles.forEach(particle => {
      document.body.appendChild(particle);
      setTimeout(() => particle.remove(), 2300);
    });
  };

  /**
   * Oculta todo el contenido de body salvo navbar, footer y overlays del sistema
   */
  const _applyHadoukenStrike = () => {
    const keepIds = new Set(['achievements-container', 'reset-achievements-btn']);
    const keepClasses = ['side-confetti', 'hadouken-flash', 'hadouken-particle'];

    Array.from(document.body.children).forEach(node => {
      const tagName = node.tagName;
      if (tagName === 'NAV' || tagName === 'FOOTER') {
        return;
      }
      if (keepIds.has(node.id)) {
        return;
      }
      if (keepClasses.some(cls => node.classList.contains(cls))) {
        return;
      }

      node.classList.add('hadouken-struck-content');
    });
  };

  /**
   * Tracker: Hadouken (↓, → y tecla de golpe)
   */
  const _trackHadouken = () => {
    //if (_normalizePath(window.location.pathname) !== 'copyright/copyright.html') {
    //  return;
    //}

    const PUNCH_KEYS = new Set(['p', 'x', 'z']);
    let step = 0;
    let resetTimer = null;

    const reset = () => {
      step = 0;
      if (resetTimer) {
        clearTimeout(resetTimer);
      }
      resetTimer = null;
    };

    const scheduleReset = () => {
      if (resetTimer) {
        clearTimeout(resetTimer);
      }
      resetTimer = setTimeout(reset, 1200);
    };

    document.addEventListener('keydown', event => {
      const target = event.target;
      if (target && (target.tagName === 'INPUT' || target.tagName === 'TEXTAREA' || target.isContentEditable)) {
        return;
      }

      const key = event.key.length === 1 ? event.key.toLowerCase() : event.key;

      if (step === 0) {
        if (key === 'ArrowDown') {
          step = 1;
          scheduleReset();
        }
        return;
      }

      if (step === 1) {
        if (key === 'ArrowRight') {
          step = 2;
          scheduleReset();
          return;
        }
        if (key === 'ArrowDown') {
          scheduleReset();
          return;
        }
        reset();
        return;
      }

      if (step === 2) {
        if (PUNCH_KEYS.has(key)) {
          _launchHadoukenFlash();
          _launchHadoukenParticles();
          _applyHadoukenStrike();
          unlock('hadouken');
          reset();
          return;
        }
        if (key === 'ArrowRight') {
          scheduleReset();
          return;
        }
        reset();
      }
    });
  };

  /**
   * Inicializa todos los trackers
   */
  const _initAllTrackers = () => {
    _trackSuperFan();
    _trackNoctambulo();
    _trackHistoriador();
    _trackCookieClicker();
    _trackPrivacyDetails();
    _trackAdBlocker();
    _trackNewsletterSubscription();
    _trackKonamiCode();
    _trackHadouken();
    _createResetButton();
  };

  /**
   * Crea un botón invisible para resetear logros (para testing)
   */
  const _createResetButton = () => {
    // Solo crear el botón si no existe ya
    if (document.getElementById('reset-achievements-btn')) {
      return;
    }

    const resetBtn = document.createElement('button');
    resetBtn.id = 'reset-achievements-btn';
    resetBtn.style.cssText = `
      position: fixed;
      width: 1px;
      height: 1px;
      padding: 0;
      margin: -1px;
      overflow: hidden;
      clip: rect(0, 0, 0, 0);
      white-space: nowrap;
      border-width: 0;
      background: transparent;
      bottom: 50%;
      right: 50%;
      z-index: -999;
      cursor: pointer;
    `;
    
    resetBtn.addEventListener('click', () => {
      clearAll();
      // Limpiar también todos los storage keys de tracking
      localStorage.removeItem(VISITED_PAGES_KEY);
      localStorage.removeItem(TEAM_BUTTON_CLICKS_KEY);
      localStorage.removeItem(HISTORIA_VISITED_KEY);
      localStorage.removeItem(PP_OPENED_SECTIONS_KEY);
      localStorage.removeItem(NEWSLETTER_CLOSED_KEY);
      console.log('✓ Todos los logros y datos de tracking han sido reseteados');
    });
    
    document.body.appendChild(resetBtn);
  };

  // API pública
  return {
    init,
    unlock,
    isUnlocked,
    getUnlocked,
    clearAll,
    getInfo
  };
})();

window.AchievementSystem = AchievementSystem;

// Auto-inicializar cuando el DOM esté listo
if (document.readyState === 'loading') {
  document.addEventListener('DOMContentLoaded', () => AchievementSystem.init());
} else {
  AchievementSystem.init();
}

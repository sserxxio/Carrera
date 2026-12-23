(() => {
  const cowTriggers = document.querySelectorAll('.cow-trigger');
  if (!cowTriggers.length) {
    return;
  }

  const spawnCow = () => {
    const cow = document.createElement('span');
    cow.className = 'faq-easter-cow';
    cow.textContent = '🐄';

    const size = 54 + Math.floor(Math.random() * 42);
    const maxX = Math.max(0, window.innerWidth - size);
    const maxY = Math.max(0, window.innerHeight - size);

    cow.style.fontSize = `${size}px`;
    cow.style.left = `${Math.floor(Math.random() * (maxX + 1))}px`;
    cow.style.top = `${Math.floor(Math.random() * (maxY + 1))}px`;
    cow.style.transform = `rotate(${Math.floor(Math.random() * 26) - 13}deg)`;

    document.body.appendChild(cow);
    setTimeout(() => {
      cow.classList.add('is-leaving');
    }, 9100);
    setTimeout(() => cow.remove(), 10000);
  };

  cowTriggers.forEach(trigger => {
    trigger.addEventListener('click', event => {
      event.preventDefault();
      spawnCow();

      if (window.AchievementSystem && typeof window.AchievementSystem.unlock === 'function') {
        window.AchievementSystem.unlock('diablo-muuuy-buena-referencia');
      }
    });
  });
})();

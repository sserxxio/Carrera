let isDragging = false;
let startX;
let startY;
let initialX = 0;
let initialY = 0;
let currentCard = null;

$(".member-card").on("mousedown", function (e) {
  isDragging = true;
  currentCard = $(this);

  startX = e.pageX;
  startY = e.pageY;

  initialX = parseInt(currentCard.css("left"), 10) || 0;
  initialY = parseInt(currentCard.css("top"), 10) || 0;

  currentCard.addClass("dragging");
  currentCard.css("position", "relative");
});

$(document).on("mousemove", e => {
  if (isDragging && currentCard) {
    const dx = e.pageX - startX;
    const dy = e.pageY - startY;

    currentCard.css({
      left: initialX + dx,
      top: initialY + dy
    });
  }
});

$(document).on("mouseup", () => {
  if (isDragging) {
    isDragging = false;
    if (currentCard) {
      currentCard.removeClass("dragging");
    }
  }
});

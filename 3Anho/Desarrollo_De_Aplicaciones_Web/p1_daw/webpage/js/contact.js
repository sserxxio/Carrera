const form = document.querySelector("form");
const emailInput = document.querySelector("#email-field input");

form.addEventListener("submit", function(e) {
    e.preventDefault();//Que no se envíe todavía, hay que comprobar

    const email = emailInput.value.trim();

    //Expresión regular clásica de email
    const emailRegex = /^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$/;

    if (!emailRegex.test(email)) {
        mostrarMensaje("Introduce un correo electrónico válido.", false);
        return;
    }

    //Mostramos el mensaje
    mostrarMensaje("Correo enviado correctamente.", true);
    form.reset();

    //Habría que mandar realmente un correo, pero como eso no entra en al ámbito de la práctica, no se implementa
});

function mostrarMensaje(texto, exito) {
    //Quitamos mensaje si ya existe
    const existing = document.getElementById("form-message");
    if (existing) existing.remove();

    //Lo metemos en un párrafo debajo del formulario
    const msg = document.createElement("p");
    msg.id = "form-message";
    msg.textContent = texto;
    msg.style.marginTop = "1rem";
    msg.style.fontWeight = "bold";
    msg.style.fontSize = "clamp(1rem,2vw,2rem)";
    if(exito) {
        msg.style.color = "#00cc88";
    } else {
        msg.style.color = "#ff4444";
    }
    form.appendChild(msg);
}
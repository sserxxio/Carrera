(deffacts Datos
    (tiene-pelo robbie)
    (tiene-manchas-oscuras robbie)
    (come-carne robbie)
    (tiene-color-leonado robbie)
    (tiene-plumas suzie)
    (vuela-bien suzie)
    (es-padre suzie pancho)
)

(deftemplate animal
    (slot nombre)
    (slot especie)
)

(defrule pelo-mamifero
	(tiene-pelo ?x)
	=>
	(assert (mamifero ?x))
)

(defrule leche-mamifero
	(produce-leche ?x)
	=>
	(assert (mamifero ?x))
)

(defrule plumas-ave
	(tiene-plumas ?x)
	=>
	(assert (ave ?x))
)

(defrule vuela-huevos-ave
	(vuela ?x)
    (pone-huevos ?x)
	=>
	(assert (ave ?x))
)

(defrule carne-carnivoro
	(come-carne ?x)
	=>
	(assert (carnivoro ?x))
)

(defrule dientes-garras-ojos-carnivoro
	(dientes-puntiagudos ?x)
    (garras ?x)
    (ojos-frente ?x)
	=>
	(assert (carnivoro ?x))
)

(defrule mamifero-pezunas-ungulado
	(tiene-pezunas ?x)
    (mamifero ?x)
	=>
	(assert (ungulado ?x))
)

(defrule mamifero-rumia-ungulado
	(rumia ?x)
    (mamifero ?x)
	=>
	(assert (ungulado ?x))
)

(defrule mamifero-leopardo
	(carnivoro ?x)
    (mamifero ?x)
    (tiene-manchas-oscuras ?x)
    (tiene-color-leonado ?x)
	=>
	(assert 
        (animal 
            (nombre ?x) 
            (especie leopardo)
        )
    )
)

(defrule mamifero-tigre
	(carnivoro ?x)
    (mamifero ?x)
    (tiene-rayas-negras ?x)
    (tiene-color-leonado ?x)
	=>
	(assert 
        (animal 
            (nombre ?x) 
            (especie tigre)
        )
    )
)

(defrule ungulado-jirafa
	(tiene-cuello-largo ?x)
    (tiene-manchas-oscuras ?x)
    (tiene-piernas-largas ?x)
    (ungulado ?x)
	=>
	(assert 
        (animal 
            (nombre ?x) 
            (especie jirafa)
        )
    )
)

(defrule rayas-ungulado
	(tiene-rayas-negras ?x)
    (ungulado ?x)
	=>
	(assert 
        (animal 
            (nombre ?x) 
            (especie zebra)
        )
    )
)

(defrule ave-avestruz
	(ave ?x)
    (no-vuela ?x)
    (tiene-cuello-largo ?x)
    (tiene-piernas-largas ?x)
    (blanco-negro ?x)
	=>
	(assert 
        (animal 
            (nombre ?x) 
            (especie avestruz)
        )
    )
)

(defrule ave-pinguino
	(ave ?x)
    (no-vuela ?x)
    (nada ?x)
    (blanco-negro ?x)
	=>
	(assert 
        (animal 
            (nombre ?x) 
            (especie pinguino)
        )
    )
)

(defrule ave-albatros
	(ave ?x)
    (vuela-bien ?x)
    
	=>
	(assert 
        (animal 
            (nombre ?x) 
            (especie albatros)
        )
    )
)

(defrule padre-especie
	(animal (nombre ?x) (especie ?e))
    (es-padre ?x ?y)
	=>
	(assert 
        (animal 
            (nombre ?y) 
            (especie ?e)
        )
    )
)
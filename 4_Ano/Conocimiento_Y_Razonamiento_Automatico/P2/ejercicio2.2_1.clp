(deffacts Datos
    (tiene-pelo robbie)
    (tiene-pezunas robbie)
    (tiene-rayas-negras robbie) 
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

(defrule mamifero-pezunas-ungulado
	(tiene-pezunas ?x)
    (mamifero ?x)
	=>
	(assert (ungulado ?x))
)

(defrule cuello-ungulado
	(tiene-cuello-alto ?x)
    (ungulado ?x)
	=>
	(assert (jirafa ?x))
)

(defrule rayas-ungulado
	(tiene-rayas-negras ?x)
    (ungulado ?x)
	=>
	(assert (zebra ?x))
)


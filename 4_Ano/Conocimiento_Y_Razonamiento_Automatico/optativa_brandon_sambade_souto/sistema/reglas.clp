(deftemplate consulta
    (slot resposta(default nil))
    (slot nome(default nil))
	(slot deporte(default nil))
	(slot tipo(default nil))
	(slot tempo(default nil))
)

;Regra 1
(defrule iniciar-consulta
    =>
	(printout t "" crlf)
    (printout t "Qué desexa facer?: " crlf)
	(printout t "------------------------" crlf)
	(printout t "1. Buscar clubes por concello" crlf)
    (printout t "2. Buscar clubes por deporte" crlf)
	(printout t "3. Buscador avanzado de clubes" crlf)
    (printout t "4. Consultar información dun concello" crlf)
	(printout t "5. Recomendame un clube" crlf)
    (printout t "6. Instalacións por concello" crlf)
    (printout t "7. Instalacións por deporte" crlf)
    (printout t "8. Instalación con maior capacidade nun concello" crlf)
    (printout t "9. Revisar instalacións sen deporte" crlf)
    (printout t "------------------------" crlf)
	(printout t "Introduza o número de resposta: " crlf)
    (assert (consulta (resposta (read))))
)


; Regra 2
(defrule preguntar-nome-concello
    ?c <- (consulta (resposta 1|3|4|5|6|8) (nome nil))
    =>
    (printout t "Introduza o nome do concello: " crlf)
    (bind ?nombre (readline))
    (modify ?c (nome ?nombre))
)

; Regra 3
(defrule preguntar-nome-deporte
    ?c <- (consulta (resposta 2|3|5|7) (deporte nil))
    =>
    (printout t "Introduza o nome do deporte: " crlf)
    (bind ?deporte (readline))
    (modify ?c (deporte ?deporte))
)

;Regra 4
(defrule buscar-deporte
    (consulta (resposta 2)(deporte ?deporte))
    (EntDepor (denominacion ?equipo)(concello ?concello)
              (modalidades ?m&:(or (str-index (str-cat "," ?deporte ",") (str-cat "," ?m ","))
                                   (str-index (str-cat ", " ?deporte ",") (str-cat "," ?m ",")))))
    =>
	(printout t "------------------------" crlf)
    (printout t "Equipo: " ?equipo crlf)
    (printout t "Concello: " ?concello crlf)
    (printout t "Deporte: " ?deporte crlf)
    (printout t "------------------------" crlf)
)

;Regra 5
(defrule buscar-concello
    (consulta (resposta 1)(nome ?c))
    (EntDepor (concello ?c)(denominacion ?equipo)(modalidades ?modalidades))
    =>
	(printout t "------------------------" crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "Equipo: " ?equipo crlf)
    (printout t "Deporte: " ?modalidades crlf)
    (printout t "------------------------" crlf)
)

;Regla 6
(defrule informacion-concello
    (consulta(resposta 4)(nome ?nome))
    (Concello(nombre ?nome)(ine ?ine)(poblacion ?poblacion))
    =>
	(printout t "------------------------" crlf)
    (printout t "Concello: " ?nome crlf)
    (printout t "Codigo INE: " ?ine crlf)
    (printout t "Poboación: " ?poblacion crlf)
	(printout t "------------------------" crlf)
)

;Regra 7
(defrule preguntar-tipo
    ?c <- (consulta (resposta 3)(tipo nil))
    =>
    (printout t "Introduza o tipo de asociación: " crlf)
    (bind ?t (readline))
    (modify ?c (tipo ?t))
)

;Regra 8
(defrule buscador-avanzado
    (consulta (resposta 3)(nome ?c) (deporte ?d)(tipo ?t))
    (EntDepor (concello ?c)(denominacion ?equipo)(tipo ?t)
              (modalidades ?m&:(or (str-index (str-cat "," ?d ",") (str-cat "," ?m ","))
                                   (str-index (str-cat ", " ?d ",") (str-cat "," ?m ",")))))
    =>
	(printout t "------------------------" crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "Equipo: " ?equipo crlf)
    (printout t "Deporte: " ?d crlf)
	(printout t "Tipo de asociación: " ?t crlf)
    (printout t "------------------------" crlf)
)

;Regra 9
(defrule recomendacion-ano
    ?c <- (consulta (resposta 5)(nome ~nil)(deporte ~nil)(tempo nil))
    =>
    (printout t "Está buscando un clube novo ou antigo?: " crlf)
	(bind ?t (read))
    (modify ?c (tempo ?t))
)

;Regra 10
(defrule recomendacion-novo
    (consulta (resposta 5)(tempo novo)(nome ?c)(deporte ?d))
    (EntDepor (concello ?c)(denominacion ?equipo)(modalidades ?d)(fecha_alta ?f))
	(test (>= (string-to-field (sub-string 7 10 ?f)) 2000))
    =>
	(printout t "------------------------" crlf)
    (printout t "Equipo: " ?equipo crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "Deporte: " ?d crlf)
    (printout t "Ano de alta: " ?f crlf)
	(printout t "------------------------" crlf)
    
)

;Regra 11
(defrule recomendacion-vello
    (consulta (resposta 5)(tempo antigo)(nome ?c)(deporte ?d))
    (EntDepor (concello ?c)(denominacion ?equipo)(modalidades ?d)(fecha_alta ?f))
	(test (< (string-to-field (sub-string 7 10 ?f)) 2000))
    =>
	(printout t "------------------------" crlf)
    (printout t "Equipo: " ?equipo crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "Deporte: " ?d crlf)
    (printout t "Ano de alta: " ?f crlf)
	(printout t "------------------------" crlf)
)

;Regra 12
(defrule instalaciones-por-concello
    (consulta (resposta 6)(nome ?c))
    (Instalacion (concello ?c)(nome ?n)(tipo ?t))
    =>
    (printout t "------------------------" crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "Instalación: " ?n crlf)
    (printout t "Tipo: " ?t crlf)
    (printout t "------------------------" crlf)
)

;Regra 13
(defrule instalaciones-por-deporte
    (consulta (resposta 7)(deporte ?d))
    (Instalacion (nome ?n)(deportes $?ds)(concello ?c))
    (test (member$ (create$ ?d) ?ds))
    =>
    (printout t "------------------------" crlf)
    (printout t "Deporte: " ?d crlf)
    (printout t "Instalación: " ?n crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "------------------------" crlf)
)

;Regra 14
(defrule instalacion-maior-capacidade
    (consulta (resposta 8)(nome ?c))
    (Instalacion (concello ?c)(nome ?n)
                 (capacidade ?cap&:(stringp ?cap)&:(numberp (string-to-field ?cap))))
    (not (Instalacion (concello ?c)
                      (capacidade ?cap2&:(stringp ?cap2)
                                        &:(numberp (string-to-field ?cap2))
                                        &:(> (string-to-field ?cap2) (string-to-field ?cap)))))
    =>
    (printout t "------------------------" crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "Instalación con maior capacidade: " ?n crlf)
    (printout t "Capacidade: " ?cap crlf)
    (printout t "------------------------" crlf)
)

;Regra 15
(defrule instalacion-sen-deporte
    (consulta (resposta 9))
    ?i <- (Instalacion (nome ?n)(deportes nil)(concello ?c))
    =>
    (printout t "------------------------" crlf)
    (printout t "Instalación sen deporte declarado: " ?n crlf)
    (printout t "Concello: " ?c crlf)
    (printout t "Marcada como revisada." crlf)
    (printout t "------------------------" crlf)
    (retract ?i)
)
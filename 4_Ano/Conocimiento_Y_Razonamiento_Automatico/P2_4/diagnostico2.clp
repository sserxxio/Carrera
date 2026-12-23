
(deftemplate Paciente
	(slot id)
	(slot fiebre (type SYMBOL)(allowed-symbols alta moderada baja no nil)(default nil))
	(slot temperatura (type FLOAT))
	(slot sarpullido (type SYMBOL)(allowed-symbols si no nil)(default nil))
	(slot exantema (type SYMBOL)(allowed-symbols si no nil)(default nil))
	(slot garganta_irritada (type SYMBOL)(allowed-symbols si no nil)(default nil))
	(slot vacunado (type SYMBOL)(allowed-symbols si no nil)(default no))
	(slot diagnostico)
)

(deffacts BHinicial
 (Paciente (temperatura 36.5) (exantema si) (id P1))
 (Paciente (temperatura 39.5) (exantema si) (id P2))
 (Paciente (temperatura 38.0) (garganta_irritada si) (id P3))
 (Paciente (temperatura 37.3) (sarpullido si) (id P4)))

(defrule NoFiebre
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (< ?t 36.7))
	=>
	(modify ?p (fiebre no))
)

(defrule FiebreBaja
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (and (>= ?t 36.7) (< ?t 37.5)))
	=>
	(modify ?p (fiebre baja))
)

(defrule FiebreModerada
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (and (>= ?t 37.5) (< ?t 39.0)))
	=>
	(modify ?p (fiebre moderada))
)

(defrule FiebreElevada
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (>= ?t 39.0))
	=>
	(modify ?p (fiebre alta))
)

(defrule Sarampion
	?p <- (Paciente (fiebre alta)(exantema si)(vacunado no)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Sarampion))
	(printout t "Diagnotico del paciente " ?x ": Sarampion" crlf)
)

(defrule Alergias
	?p <- (Paciente (fiebre ~alta)(exantema si)(id ?x)(vacunado no)(diagnostico nil))
	=>
	(modify ?p (diagnostico Alergias))
	(printout t "Diagnotico del paciente " ?x ": Alergias" crlf)
)

(defrule AlergiasVacunado
	?p <- (Paciente (exantema si)(vacunado si)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Alergias))
	(printout t "Diagnotico del paciente " ?x ": Alergias" crlf)
)
	
(defrule AlergiasSarpullido
	?p <- (Paciente (sarpullido si)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Alergias))
	(printout t "Diagnotico del paciente " ?x ": Alergias" crlf)
)

(defrule Gripe_comun
	?p <- (Paciente (fiebre moderada|alta)(garganta_irritada si)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Gripe_comun))
	(printout t "Diagnotico del paciente " ?x ": Gripe comun" crlf)
)


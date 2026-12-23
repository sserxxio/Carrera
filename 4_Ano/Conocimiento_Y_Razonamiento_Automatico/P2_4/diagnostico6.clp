
(deftemplate Paciente
	(slot id(type SYMBOL))
	(slot fiebre (type SYMBOL)(allowed-symbols alta moderada baja no desconocido nil)(default nil))
	(slot temperatura)
	(slot sarpullido (type SYMBOL)(allowed-symbols si no desconocido nil)(default nil))
	(slot exantema (type SYMBOL)(allowed-symbols si no desconocido nil)(default nil))
	(slot garganta_irritada (type SYMBOL)(allowed-symbols si no desconocido nil)(default nil))
	(slot vacunado (type SYMBOL)(allowed-symbols si no desconocido nil)(default nil))
	(slot diagnostico (type SYMBOL))
)

(deffacts BHinicial
	(Paciente (id P14))
	(Paciente (id P13))
	(Paciente (id P12) (exantema no) (temperatura 40.0) (sarpullido si))
	(Paciente (id P11) (sarpullido no) (exantema no) (temperatura 35.0))
	(Paciente (id P10) (garganta_irritada si))
	(Paciente (id P9) (temperatura 37.0))
	(Paciente (id P8) (temperatura 40.0))
	(Paciente (id P7) (garganta_irritada si))
	(Paciente (id P6) (garganta_irritada no) (exantema no) (sarpullido si) (temperatura 35.0))
	(Paciente (id P5) (vacunado si) (exantema si) (temperatura desconocido))
	(Paciente (id P4) (exantema si) (temperatura 37.3))
	(Paciente (id P3) (garganta_irritada si) (temperatura 38.0))
	(Paciente (id P2) (exantema si) (vacunado no) (temperatura 39.5))
	(Paciente (id P1) (exantema si) (temperatura 36.5))
)

(defrule TempDesc
	?p <- (Paciente (fiebre nil)(temperatura desconocido))
	=>
	(modify ?p (fiebre desconocido))
)

(defrule NoFiebre
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (numberp ?t))
	(test (< ?t 36.7))
	=>
	(modify ?p (fiebre no))
)

(defrule FiebreBaja
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (numberp ?t))
	(test (and (>= ?t 36.7) (< ?t 37.5)))
	=>
	(modify ?p (fiebre baja))
)

(defrule FiebreModerada
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (numberp ?t))
	(test (and (>= ?t 37.5) (< ?t 39.0)))
	=>
	(modify ?p (fiebre moderada))
)

(defrule FiebreElevada
	?p <- (Paciente (fiebre nil)(temperatura ?t))
	(test (numberp ?t))
	(test (>= ?t 39.0))
	=>
	(modify ?p (fiebre alta))
)

(defrule Sarampion
	?p <- (Paciente (fiebre alta)(exantema si)(vacunado no)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Sarampion))
	(printout t "Diagnóstico del paciente " ?x ": Sarampion" crlf)
)

(defrule Alergias
	?p <- (Paciente (fiebre no|moderada|baja)(exantema si)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Alergias))
	(printout t "Diagnóstico del paciente " ?x ": Alergias" crlf)
)

(defrule AlergiasVacunado
	?p <- (Paciente (exantema si)(vacunado si)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Alergias))
	(printout t "Diagnóstico del paciente " ?x ": Alergias" crlf)
)
	
(defrule AlergiasSarpullido
	?p <- (Paciente (sarpullido si)(exantema no)(garganta_irritada no)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Alergias))
	(printout t "Diagnóstico del paciente " ?x ": Alergias" crlf)
)

(defrule Gripe_comun
	?p <- (Paciente (fiebre moderada|alta)(garganta_irritada si)(id ?x)(diagnostico nil))
	=>
	(modify ?p (diagnostico Gripe_comun))
	(printout t "Diagnóstico del paciente " ?x ": Gripe comun" crlf)
)

(defrule SinDiagnostico
   ?p <- (Paciente
			(fiebre ~nil)
			(exantema ~nil)
			(sarpullido ~nil)
			(garganta_irritada ~nil)
			(vacunado ~nil)
			(id ?x)
			(diagnostico nil))
   =>
   (modify ?p (diagnostico desconocido))
   (printout t "No se ha encontrado un diagnóstico válido para el paciente: " ?x crlf)
)

(defrule RSarp
	?p <- (Paciente (id ?x)(garganta_irritada ~nil)(temperatura ~nil)(sarpullido nil) (diagnostico nil))
	=>
	(printout t "Presenta el paciente " ?x " sarpullido?: ")
	(bind ?t (read))
	(modify ?p (sarpullido ?t))
)

(defrule RGar
	?p <- (Paciente (id ?x)(exantema ~nil)(vacunado ~nil) (fiebre ~nil) (garganta_irritada nil) (diagnostico nil))
	=>
	(printout t "Presenta el paciente " ?x " irritación de garganta?: ")
	(bind ?t (read))
	(modify ?p (garganta_irritada ?t))
)

(defrule RGarExDesc
	?p <- (Paciente (id ?x)(exantema desconocido|no) (fiebre ~nil) (garganta_irritada nil) (diagnostico nil))
	=>
	(printout t "Presenta el paciente "?x" irritación de garganta?: ")
	(bind ?t (read))
	(modify ?p (garganta_irritada ?t) (vacunado desconocido))
)

(defrule RVac
	?p <- (Paciente (id ?x)(fiebre ~nil)(exantema si|desconocido)(vacunado nil) (diagnostico nil))
	=>
	(printout t "Esta el paciente "?x" vacunado?: ")
	(bind ?t (read))
	(modify ?p (vacunado ?t))
)

(defrule RExan
	?p <- (Paciente (id ?x)(temperatura ~nil)(exantema nil) (diagnostico nil))
	=>
	(printout t "El paciente "?x" presenta algún exantema?: ")
	(bind ?t (read))
	(modify ?p (exantema ?t))
)

(defrule RTemp
	?p <- (Paciente (id ?x)(temperatura nil) (diagnostico nil))
	=>
	(printout t "Introduce la temperatura del paciente "?x": ")
	(bind ?t (read))
	(modify ?p (temperatura ?t))
)
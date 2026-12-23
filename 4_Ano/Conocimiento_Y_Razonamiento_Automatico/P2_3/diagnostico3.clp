
(deftemplate Paciente
	(slot id)
	(slot fiebre (type SYMBOL)(allowed-symbols alta moderada baja no)(default no))
	(slot sarpullido (type SYMBOL)(allowed-symbols si no)(default no))
	(slot exantema (type SYMBOL)(allowed-symbols si no)(default no))
	(slot garganta_irritada (type SYMBOL)(allowed-symbols si no)(default no))
	(slot vacunado (type SYMBOL)(allowed-symbols si no)(default si))
)

(deffacts BHinicial
	(Paciente (fiebre alta) (exantema si) (id P2)) 
	(Paciente (fiebre moderada) (garganta_irritada si) (id P3))
	(Paciente (fiebre baja) (sarpullido si) (id P4))
)

(deftemplate diagnostico
	(slot id)
	(slot enfermedad)
)

(defrule Sarampion
	(Paciente (fiebre alta)(exantema si)(vacunado no)(id ?x))
	=>
	(assert (diagnostico(enfermedad Sarampion)(id ?x)))
)

(defrule Alergias
	(Paciente (fiebre ~alta)(exantema si)(id ?x))
	=>
	(assert (diagnostico(enfermedad Alergias)(id ?x)))
)

(defrule AlergiasVacunado
	(Paciente (exantema si)(vacunado si)(id ?x))
	=>
	(assert (diagnostico(enfermedad Alergias)(id ?x)))
)
	
(defrule AlergiasSarpullido
	(Paciente (sarpullido si)(id ?x))
	=>
	(assert (diagnostico(enfermedad Alergias)(id ?x)))
)

(defrule Gripe_comun
	(Paciente (fiebre moderada|alta)(garganta_irritada si)(id ?x))
	=>
	(assert (diagnostico(enfermedad Gripe_comun)(id ?x)))
)

(defrule diagnosticar
	(diagnostico (enfermedad ?d)(id ?x))
	=>
	(printout t "Diagnostico del paciente " ?x ": " ?d crlf)
)

(defrule TratamientoSarampion
	(diagnostico (enfermedad Sarampion) (id ?x))
	=>
	(printout t "Tratamiento para el sarampion de " ?x ": Descanso y tratamiento de ayuda" crlf)
)

(defrule TratamientoAlergias
	(diagnostico (enfermedad Alergias) (id ?x))
	=>
	(printout t "Tratamiento para la alergia de " ?x ": Antihistaminicos" crlf)
)

(defrule TratamientoGripe
	(diagnostico (enfermedad Gripe_comun) (id ?x))
	=>
	(printout t "Tratamiento para la gripe comun de " ?x ": Descanso en la cama" crlf)
)
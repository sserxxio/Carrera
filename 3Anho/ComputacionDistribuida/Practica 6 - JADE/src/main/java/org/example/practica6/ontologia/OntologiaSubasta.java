package org.example.practica6.ontologia;

import jade.content.onto.*;
import jade.content.schema.*;

import static jade.content.onto.BasicOntology.INTEGER;
import static jade.content.onto.BasicOntology.STRING;

public class OntologiaSubasta extends Ontology {

    public static final String NAME = "Subasta-Ontologia";
    private static Ontology instance = new OntologiaSubasta();

    public static Ontology getInstance() {
        return instance;
    }

    private OntologiaSubasta() {
        super(NAME, BasicOntology.getInstance());

        try {
            //Conceptos
            add(new ConceptSchema("Libro"), Libro.class);

            //Predicados
            add(new PredicateSchema("PrecioActual"), PrecioActual.class);
            add(new PredicateSchema("Adjudicar"), Adjudicar.class);

            //Acciones
            //add(new AgentActionSchema("ComenzarSubasta"), ComenzarSubasta.class);
            add(new AgentActionSchema("Pujar"), Pujar.class);
            add(new AgentActionSchema("Retraerse"), Retraerse.class);

            //Esquemas
            ConceptSchema libroSchema = (ConceptSchema) getSchema("Libro");
            libroSchema.add("titulo", (PrimitiveSchema) getSchema(STRING));

            PredicateSchema precioActualSchema = (PredicateSchema) getSchema("PrecioActual");
            precioActualSchema.add("libro", libroSchema);
            precioActualSchema.add("precio", (PrimitiveSchema) getSchema(INTEGER));

            PredicateSchema adjudicarSchema = (PredicateSchema) getSchema("Adjudicar");
            adjudicarSchema.add("libro", libroSchema);
            adjudicarSchema.add("precioFinal", (PrimitiveSchema) getSchema(INTEGER));

            AgentActionSchema pujarSchema = (AgentActionSchema) getSchema("Pujar");
            pujarSchema.add("libro", libroSchema);
            pujarSchema.add("precio", (PrimitiveSchema) getSchema(INTEGER));

            AgentActionSchema retraerseSchema = (AgentActionSchema) getSchema("Retraerse");
            retraerseSchema.add("libro", libroSchema);

        } catch (OntologyException e) {
            e.printStackTrace();
        }
    }
}


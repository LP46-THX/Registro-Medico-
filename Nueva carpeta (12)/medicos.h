/*
 Proyecto: Medic_P&G
 Autores: Luis Posso y Gabriel Quinde
 Fecha de generación: 2026-01-14 10:12:49
 Descripción: Módulos base en C para gestión de usuarios, médicos, pacientes, citas, reportes y UI.
 Nota: Persistencia unificada en archivo de texto: "Medic_P&G.txt".
*/

#ifndef MEDICOS_H
#define MEDICOS_H

#include <stdio.h>
#include <stdbool.h>

#define MAX_MEDICOS 256

typedef struct {
    int id;
    char nombre[64];
    char especialidad[64];
    char telefono[32];
} Medico;

typedef struct {
    Medico arr[MAX_MEDICOS];
    int count;
} Medicos;

void medicos_init(Medicos *m);
bool medicos_agregar(Medicos *m, Medico md);
Medico *medicos_buscar_por_id(Medicos *m, int id);
bool medicos_eliminar(Medicos *m, int id);
void medicos_listar(const Medicos *m);

#endif /* MEDICOS_H */

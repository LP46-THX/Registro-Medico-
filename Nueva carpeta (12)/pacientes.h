/*
 Proyecto: Medic_P&G
 Autores: Luis Posso y Gabriel Quinde
 Fecha de generación: 2026-01-14 10:12:49
 Descripción: Módulos base en C para gestión de usuarios, médicos, pacientes, citas, reportes y UI.
 Nota: Persistencia unificada en archivo de texto: "Medic_P&G.txt".
*/

#ifndef PACIENTES_H
#define PACIENTES_H

#include <stdio.h>
#include <stdbool.h>

#define MAX_PACIENTES 512

typedef struct {
    int id;
    char nombre[64];
    char cedula[16];
    char telefono[32];
} Paciente;

typedef struct {
    Paciente arr[MAX_PACIENTES];
    int count;
} Pacientes;

void pacientes_init(Pacientes *p);
bool pacientes_agregar(Pacientes *p, Paciente pc);
Paciente *pacientes_buscar_por_id(Pacientes *p, int id);
bool pacientes_eliminar(Pacientes *p, int id);
void pacientes_listar(const Pacientes *p);

#endif /* PACIENTES_H */

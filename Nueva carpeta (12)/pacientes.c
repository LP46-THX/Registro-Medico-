/*
 Proyecto: Medic_P&G
 Autores: Luis Posso y Gabriel Quinde
 Fecha de generación: 2026-01-14 10:12:49
 Descripción: Módulos base en C para gestión de usuarios, médicos, pacientes, citas, reportes y UI.
 Nota: Persistencia unificada en archivo de texto: "Medic_P&G.txt".
*/

#include "pacientes.h"
#include <string.h>
#include <stdio.h>

void pacientes_init(Pacientes *p) {
    if (!p) return;
    p->count = 0;
}

bool pacientes_agregar(Pacientes *p, Paciente pc) {
    if (!p) return false;
    if (p->count >= MAX_PACIENTES) return false;
    if (pacientes_buscar_por_id(p, pc.id)) return false;
    p->arr[p->count++] = pc;
    return true;
}

Paciente *pacientes_buscar_por_id(Pacientes *p, int id) {
    if (!p) return NULL;
    for (int i = 0; i < p->count; ++i) {
        if (p->arr[i].id == id) return &p->arr[i];
    }
    return NULL;
}

bool pacientes_eliminar(Pacientes *p, int id) {
    if (!p) return false;
    for (int i = 0; i < p->count; ++i) {
        if (p->arr[i].id == id) {
            for (int j = i; j < p->count - 1; ++j) p->arr[j] = p->arr[j+1];
            p->count--;
            return true;
        }
    }
    return false;
}

void pacientes_listar(const Pacientes *p) {
    if (!p) return;
    printf("\n=== Pacientes (%d) ===\n", p->count);
    for (int i = 0; i < p->count; ++i) {
        const Paciente *x = &p->arr[i];
        printf("[#%d] %s - CI:%s, tel=%s\n", x->id, x->nombre, x->cedula, x->telefono);
    }
}

/*
 Proyecto: Medic_P&G
 Autores: Luis Posso y Gabriel Quinde
 Fecha de generación: 2026-01-14 10:12:49
 Descripción: Módulos base en C para gestión de usuarios, médicos, pacientes, citas, reportes y UI.
 Nota: Persistencia unificada en archivo de texto: "Medic_P&G.txt".
*/

#include "medicos.h"
#include <string.h>
#include <stdio.h>

void medicos_init(Medicos *m) {
    if (!m) return;
    m->count = 0;
}

bool medicos_agregar(Medicos *m, Medico md) {
    if (!m) return false;
    if (m->count >= MAX_MEDICOS) return false;
    if (medicos_buscar_por_id(m, md.id)) return false;
    m->arr[m->count++] = md;
    return true;
}

Medico *medicos_buscar_por_id(Medicos *m, int id) {
    if (!m) return NULL;
    for (int i = 0; i < m->count; ++i) {
        if (m->arr[i].id == id) return &m->arr[i];
    }
    return NULL;
}

bool medicos_eliminar(Medicos *m, int id) {
    if (!m) return false;
    for (int i = 0; i < m->count; ++i) {
        if (m->arr[i].id == id) {
            for (int j = i; j < m->count - 1; ++j) m->arr[j] = m->arr[j+1];
            m->count--;
            return true;
        }
    }
    return false;
}

void medicos_listar(const Medicos *m) {
    if (!m) return;
    printf("\n=== Médicos (%d) ===\n", m->count);
    for (int i = 0; i < m->count; ++i) {
        const Medico *x = &m->arr[i];
        printf("[#%d] %s - %s, tel=%s\n", x->id, x->nombre, x->especialidad, x->telefono);
    }
}

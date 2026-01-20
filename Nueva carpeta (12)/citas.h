
/*
Proyecto: Medic_P&G
Autores: Luis Posso y Gabriel Quinde
Descripción: Gestión de citas (sin receta / con receta) en archivos .txt.
*/

#ifndef CITAS_H
#define CITAS_H

#include <stdbool.h>

typedef struct {
	char id[4];              // "001", "002", ...
	char paciente[64];
	char medico[64];
	char especialidad[32];
	char fecha[11];          // DD/MM/AAAA
	char hora[6];            // HH:MM
} CitaTxt;

/* Archivos */
#define RUTA_CITAS_DISP      "citas_disponibles.txt"
#define RUTA_CITAS_CONREC    "citas_con_receta.txt"

/* Listado y validaciones */
void citas_listar_disponibles(void);
void citas_listar_con_receta(void);

/* Agendar, reagendar, borrar (en citas_disponibles.txt) */
int citas_agendar(const char *paciente, const char *medico, const char *especialidad,
				  const char *fecha, const char *hora);
int citas_reagendar(const char *id, const char *nueva_fecha, const char *nueva_hora);
int citas_borrar_disponible(const char *id);

/* Reglas de negocio */
int citas_validar_disponible(const char *medico, const char *especialidad,
							 const char *fecha, const char *hora); // conflict, especialidad
int citas_generar_id(char out[4]); // lee DISP y CONREC y genera siguiente

/* Movimiento a citas con receta */
int citas_mover_a_con_receta(const char *id); // elimina de DISP y agrega a CONREC (mismos datos)

/* Eliminación por usuario vinculado (admin) */
int citas_eliminar_por_medico(const char *medico);
int citas_eliminar_por_paciente(const char *paciente);

#endif /* CITAS_H */

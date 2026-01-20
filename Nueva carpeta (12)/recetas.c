
/*
 Proyecto: Medic_P&G
 Autores: Luis Posso y Gabriel Quinde
 Descripción: Implementación de recetas médicas.
*/

#include "recetas.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int append_cabecera_si_nuevo(const char *ruta) {
    FILE *f = fopen(ruta, "r");
    if (f) { fclose(f); return 0; }
    f = fopen(ruta, "w");
    if (!f) return -1;
    fprintf(f, "# Medic_P&G Recetas v1\n");
    fclose(f);
    return 0;
}

static int parse_cita_line(const char *line, CitaTxt *c) {
    // ID|Paciente|Medico|Especialidad|Fecha|Hora
    if (!line || !c) return -1;
    char id[8], pac[64], med[64], esp[32], fe[16], ho[8];
    id[0]=pac[0]=med[0]=esp[0]=fe[0]=ho[0]='\0';
    int n = sscanf(line, "%7[^|]|%63[^|]|%63[^|]|%31[^|]|%10[^|]|%5[^\n]",
                   id, pac, med, esp, fe, ho);
    if (n != 6) return -2;
    strncpy(c->id, id, sizeof(c->id));
    strncpy(c->paciente, pac, sizeof(c->paciente));
    strncpy(c->medico, med, sizeof(c->medico));
    strncpy(c->especialidad, esp, sizeof(c->especialidad));
    strncpy(c->fecha, fe, sizeof(c->fecha));
    strncpy(c->hora, ho, sizeof(c->hora));
    return 0;
}

int recetas_append(const RecetaTxt *R) {
    if (!R) return -1;
    if (append_cabecera_si_nuevo(RUTA_RECETAS)!=0) return -2;
    FILE *f = fopen(RUTA_RECETAS, "a");
    if (!f) return -3;
    fprintf(f, "%s|%s|%s|%s|%s|%s|%s\n",
            R->cita_id, R->paciente, R->medico, R->especialidad, R->fecha, R->hora, R->texto);
    fclose(f);
    return 0;
}

int recetas_crear_desde_cita(const char *id_cita, const char *texto) {
    // leer la cita de DISP, mover a CONREC y crear receta
    FILE *f = fopen(RUTA_CITAS_DISP, "r");
    if (!f) return -1;
    char line[512];
    // cabecera
    if (!fgets(line, sizeof(line), f)) { fclose(f); return -2; }

    CitaTxt target; int found=0;
    while (fgets(line, sizeof(line), f)) {
        CitaTxt c;
        if (parse_cita_line(line, &c)==0 && strcmp(c.id, id_cita)==0) {
            target = c; found=1; break;
        }
    }
    fclose(f);
    if (!found) return -3;

    // mover cita
    if (citas_mover_a_con_receta(id_cita)!=0) return -4;

    // crear receta
    RecetaTxt R;
    strncpy(R.cita_id, target.id, sizeof(R.cita_id));
    strncpy(R.paciente, target.paciente, sizeof(R.paciente));
    strncpy(R.medico, target.medico, sizeof(R.medico));
    strncpy(R.especialidad, target.especialidad, sizeof(R.especialidad));
    strncpy(R.fecha, target.fecha, sizeof(R.fecha));
    strncpy(R.hora, target.hora, sizeof(R.hora));
    strncpy(R.texto, texto, sizeof(R.texto));
    return recetas_append(&R);
}

void recetas_listar_por_paciente(const char *paciente) {
    FILE *f = fopen(RUTA_RECETAS, "r");
    if (!f) { printf("No hay archivo de recetas.\n"); return; }
    char line[512];
    if (!fgets(line, sizeof(line), f)) { fclose(f); return; }
    printf("ID|Paciente|Medico|Especialidad|Fecha|Hora|Receta\n");
    while (fgets(line, sizeof(line), f)) {
        // formato receta
        char id[8], pac[64], med[64], esp[32], fe[16], ho[8], rx[256];
        id[0]=pac[0]=med[0]=esp[0]=fe[0]=ho[0]=rx[0]='\0';
        int n = sscanf(line, "%7[^|]|%63[^|]|%63[^|]|%31[^|]|%10[^|]|%5[^|]|%255[^\n]",
                       id, pac, med, esp, fe, ho, rx);
        if (n==7 && strcmp(pac, paciente)==0) {
            printf("%s|%s|%s|%s|%s|%s|%s\n", id, pac, med, esp, fe, ho, rx);
        }
    }
    fclose(f);
}

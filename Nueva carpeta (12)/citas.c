
/*
Proyecto: Medic_P&G
Autores: Luis Posso y Gabriel Quinde
Descripción: Implementación de citas en archivos de texto.
*/

#include "citas.h"
#include "QNOXP.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int parse_cita_line(const char *line, CitaTxt *c) {
	// Formato: ID|Paciente|Medico|Especialidad|Fecha|Hora
	if (!line || !c) return -1;
	char id[8], pac[64], med[64], esp[32], fe[16], ho[8];
	id[0]=pac[0]=med[0]=esp[0]=fe[0]=ho[0]='\0';
	int n = sscanf(line, "%7[^|]|%63[^|]|%63[^|]|%31[^|]|%10[^|]|%5[^\n]",
				   id, pac, med, esp, fe, ho);
	if (n != 6) return -2;
	strncpy(c->id, id, sizeof(c->id));                  c->id[sizeof(c->id)-1]='\0';
	strncpy(c->paciente, pac, sizeof(c->paciente));     c->paciente[sizeof(c->paciente)-1]='\0';
	strncpy(c->medico, med, sizeof(c->medico));         c->medico[sizeof(c->medico)-1]='\0';
	strncpy(c->especialidad, esp, sizeof(c->especialidad)); c->especialidad[sizeof(c->especialidad)-1]='\0';
	strncpy(c->fecha, fe, sizeof(c->fecha));            c->fecha[sizeof(c->fecha)-1]='\0';
	strncpy(c->hora, ho, sizeof(c->hora));              c->hora[sizeof(c->hora)-1]='\0';
	return 0;
}

static void imprimir_tabla_header(void) {
	printf("ID|Nombre Paciente|Nombre Médico|Especialidad|Fecha|Hora\n");
}

void citas_listar_disponibles(void) {
	FILE *f = fopen(RUTA_CITAS_DISP, "r");
	if (!f) { printf("No hay archivo de citas disponibles.\n"); return; }
	char line[512];
	// cabecera
	if (!fgets(line, sizeof(line), f)) { fclose(f); return; }
	imprimir_tabla_header();
	while (fgets(line, sizeof(line), f)) {
		CitaTxt c;
		if (parse_cita_line(line, &c) == 0) {
			printf("%s|%s|%s|%s|%s|%s\n", c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
		} else {
			printf("%s", line);
		}
	}
	fclose(f);
}

void citas_listar_con_receta(void) {
	FILE *f = fopen(RUTA_CITAS_CONREC, "r");
	if (!f) { printf("No hay archivo de citas con receta.\n"); return; }
	char line[512];
	// cabecera
	if (!fgets(line, sizeof(line), f)) { fclose(f); return; }
	imprimir_tabla_header();
	while (fgets(line, sizeof(line), f)) {
		CitaTxt c;
		if (parse_cita_line(line, &c) == 0) {
			printf("%s|%s|%s|%s|%s|%s\n", c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
		} else {
			printf("%s", line);
		}
	}
	fclose(f);
}

int citas_generar_id(char out[4]) {
	int maxid = 0;
	const char *rutas[2] = { RUTA_CITAS_DISP, RUTA_CITAS_CONREC };
	for (int k = 0; k < 2; ++k) {
		FILE *f = fopen(rutas[k], "r");
		if (!f) continue;
		char line[512];
		// cabecera
		if (!fgets(line, sizeof(line), f)) { fclose(f); continue; }
		while (fgets(line, sizeof(line), f)) {
			CitaTxt c;
			if (parse_cita_line(line, &c)==0) {
				int idn = atoi(c.id);
				if (idn > maxid) maxid = idn;
			}
		}
		fclose(f);
	}
	int next = maxid + 1;
	if (next > 999) next = 999; // evitar truncamiento
	snprintf(out, 4, "%03d", next); // "001".."999"
	return 0;
}

static int existe_conflicto(const char *medico, const char *fecha, const char *hora) {
	const char *rutas[2] = { RUTA_CITAS_DISP, RUTA_CITAS_CONREC };
	for (int k = 0; k < 2; ++k) {
		FILE *f = fopen(rutas[k], "r");
		if (!f) continue;
		char line[512];
		// cabecera
		if (!fgets(line, sizeof(line), f)) { fclose(f); continue; }
		while (fgets(line, sizeof(line), f)) {
			CitaTxt c;
			if (parse_cita_line(line, &c)==0) {
				if (strcmp(c.medico, medico)==0 &&
					strcmp(c.fecha, fecha)==0 &&
					strcmp(c.hora, hora)==0) {
					fclose(f);
					return 1;
				}
			}
		}
		fclose(f);
	}
	return 0;
}

int citas_validar_disponible(const char *medico, const char *especialidad,
							 const char *fecha, const char *hora) {
	(void)especialidad; // validación se hace contra Usuarios (médico-especialidad)
	if (qnoxp_validar_fecha_ddmmaaaa(fecha)!=0) return -1;
	if (qnoxp_validar_hora_hhmm(hora)!=0) return -2;
	if (existe_conflicto(medico, fecha, hora)) return -3;
	return 0;
}
							 
							 static int append_cabecera_si_nuevo(const char *ruta) {
								 FILE *f = fopen(ruta, "r");
								 if (f) { fclose(f); return 0; }
								 f = fopen(ruta, "w");
								 if (!f) return -1;
								 fprintf(f, "# Medic_P&G Citas v1\n");
								 fclose(f);
								 return 0;
							 }
							 
							 int citas_agendar(const char *paciente, const char *medico, const char *especialidad,
											   const char *fecha, const char *hora) {
								 if (append_cabecera_si_nuevo(RUTA_CITAS_DISP)!=0) return -1;
								 char id[4];
								 citas_generar_id(id);
								 FILE *f = fopen(RUTA_CITAS_DISP, "a");
								 if (!f) return -2;
								 fprintf(f, "%s|%s|%s|%s|%s|%s\n", id, paciente, medico, especialidad, fecha, hora);
								 fclose(f);
								 return 0;
							 }
											   
											   int citas_reagendar(const char *id, const char *nueva_fecha, const char *nueva_hora) {
												   if (qnoxp_validar_fecha_ddmmaaaa(nueva_fecha)!=0) return -1;
												   if (qnoxp_validar_hora_hhmm(nueva_hora)!=0) return -2;
												   
												   FILE *f = fopen(RUTA_CITAS_DISP, "r");
												   if (!f) return -3;
												   FILE *tmp = fopen("citas_tmp.txt", "w");
												   if (!tmp) { fclose(f); return -4; }
												   char line[512];
												   // cabecera
												   if (!fgets(line, sizeof(line), f)) { fclose(f); fclose(tmp); return -5; }
												   fprintf(tmp, "%s", line);
												   
												   int found = 0;
												   while (fgets(line, sizeof(line), f)) {
													   CitaTxt c;
													   int ok = parse_cita_line(line, &c);
													   if (ok==0 && strcmp(c.id, id)==0) {
														   if (existe_conflicto(c.medico, nueva_fecha, nueva_hora)) {
															   fclose(f); fclose(tmp);
															   remove("citas_tmp.txt");
															   return -6;
														   }
														   strncpy(c.fecha, nueva_fecha, sizeof(c.fecha)); c.fecha[sizeof(c.fecha)-1]='\0';
														   strncpy(c.hora, nueva_hora, sizeof(c.hora));    c.hora[sizeof(c.hora)-1]='\0';
														   found = 1;
														   fprintf(tmp, "%s|%s|%s|%s|%s|%s\n",
																   c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
													   } else if (ok==0) {
														   fprintf(tmp, "%s|%s|%s|%s|%s|%s\n",
																   c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
													   } else {
														   fprintf(tmp, "%s", line);
													   }
												   }
												   fclose(f); fclose(tmp);
												   if (!found) { remove("citas_tmp.txt"); return -7; }
												   remove(RUTA_CITAS_DISP);
												   rename("citas_tmp.txt", RUTA_CITAS_DISP);
												   return 0;
											   }
											   
											   int citas_borrar_disponible(const char *id) {
												   FILE *f = fopen(RUTA_CITAS_DISP, "r");
												   if (!f) return -1;
												   FILE *tmp = fopen("citas_tmp.txt", "w");
												   if (!tmp) { fclose(f); return -2; }
												   char line[512];
												   if (!fgets(line, sizeof(line), f)) { fclose(f); fclose(tmp); return -3; }
												   fprintf(tmp, "%s", line);
												   int removed = 0;
												   while (fgets(line, sizeof(line), f)) {
													   CitaTxt c;
													   int ok = parse_cita_line(line, &c);
													   if (ok==0 && strcmp(c.id, id)==0) { removed = 1; continue; }
													   if (ok==0) {
														   fprintf(tmp, "%s|%s|%s|%s|%s|%s\n",
																   c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
													   } else {
														   fprintf(tmp, "%s", line);
													   }
												   }
												   fclose(f); fclose(tmp);
												   if (!removed) { remove("citas_tmp.txt"); return -4; }
												   remove(RUTA_CITAS_DISP);
												   rename("citas_tmp.txt", RUTA_CITAS_DISP);
												   return 0;
											   }
											   
											   int citas_mover_a_con_receta(const char *id) {
												   FILE *f = fopen(RUTA_CITAS_DISP, "r");
												   if (!f) return -1;
												   FILE *tmp = fopen("citas_tmp.txt", "w");
												   if (!tmp) { fclose(f); return -2; }
												   char line[512];
												   if (!fgets(line, sizeof(line), f)) { fclose(f); fclose(tmp); return -3; }
												   fprintf(tmp, "%s", line);
												   
												   // aseguro cabecera en CONREC
												   FILE *fc;
												   {
													   FILE *check = fopen(RUTA_CITAS_CONREC, "r");
													   if (!check) {
														   fc = fopen(RUTA_CITAS_CONREC, "w");
														   if (!fc) { fclose(f); fclose(tmp); return -4; }
														   fprintf(fc, "# Medic_P&G Citas v1\n");
													   } else {
														   fclose(check);
														   fc = fopen(RUTA_CITAS_CONREC, "a");
														   if (!fc) { fclose(f); fclose(tmp); return -5; }
													   }
												   }
												   
												   int moved = 0;
												   while (fgets(line, sizeof(line), f)) {
													   CitaTxt c;
													   int ok = parse_cita_line(line, &c);
													   if (ok==0 && strcmp(c.id, id)==0) {
														   fprintf(fc, "%s|%s|%s|%s|%s|%s\n",
																   c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
														   moved = 1;
														   continue;
													   }
													   if (ok==0) {
														   fprintf(tmp, "%s|%s|%s|%s|%s|%s\n",
																   c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
													   } else {
														   fprintf(tmp, "%s", line);
													   }
												   }
												   fclose(f); fclose(fc); fclose(tmp);
												   if (!moved) { remove("citas_tmp.txt"); return -6; }
												   remove(RUTA_CITAS_DISP);
												   rename("citas_tmp.txt", RUTA_CITAS_DISP);
												   return 0;
											   }
											   
											   int citas_eliminar_por_medico(const char *medico) {
												   FILE *f = fopen(RUTA_CITAS_DISP, "r");
												   if (!f) return -1;
												   FILE *tmp = fopen("citas_tmp.txt", "w");
												   if (!tmp) { fclose(f); return -2; }
												   char line[512];
												   if (!fgets(line, sizeof(line), f)) { fclose(f); fclose(tmp); return -3; }
												   fprintf(tmp, "%s", line);
												   int removed_any = 0;
												   while (fgets(line, sizeof(line), f)) {
													   CitaTxt c;
													   int ok = parse_cita_line(line, &c);
													   if (ok==0 && strcmp(c.medico, medico)==0) { removed_any=1; continue; }
													   if (ok==0) {
														   fprintf(tmp, "%s|%s|%s|%s|%s|%s\n",
																   c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
													   } else {
														   fprintf(tmp, "%s", line);
													   }
												   }
												   fclose(f); fclose(tmp);
												   remove(RUTA_CITAS_DISP);
												   rename("citas_tmp.txt", RUTA_CITAS_DISP);
												   return removed_any ? 0 : -4;
											   }
											   
											   int citas_eliminar_por_paciente(const char *paciente) {
												   FILE *f = fopen(RUTA_CITAS_DISP, "r");
												   if (!f) return -1;
												   FILE *tmp = fopen("citas_tmp.txt", "w");
												   if (!tmp) { fclose(f); return -2; }
												   char line[512];
												   if (!fgets(line, sizeof(line), f)) { fclose(f); fclose(tmp); return -3; }
												   fprintf(tmp, "%s", line);
												   int removed_any = 0;
												   while (fgets(line, sizeof(line), f)) {
													   CitaTxt c;
													   int ok = parse_cita_line(line, &c);
													   if (ok==0 && strcmp(c.paciente, paciente)==0) { removed_any=1; continue; }
													   if (ok==0) {
														   fprintf(tmp, "%s|%s|%s|%s|%s|%s\n",
																   c.id, c.paciente, c.medico, c.especialidad, c.fecha, c.hora);
													   } else {
														   fprintf(tmp, "%s", line);
													   }
												   }
												   fclose(f); fclose(tmp);
												   remove(RUTA_CITAS_DISP);
												   rename("citas_tmp.txt", RUTA_CITAS_DISP);
												   return removed_any ? 0 : -4;
											   }
											   

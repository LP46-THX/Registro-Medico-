
/*
Proyecto: Medic_P&G
Autores: Luis Posso y Gabriel Quinde
Descripción: Implementación de usuarios y persistencia.
Nota: Archivo: "usuarios.txt"
*/

#include "usuarios.h"
#include <string.h>
#include <stdio.h>

static const char *ROL_STR_ADMIN   = "ADMIN";
static const char *ROL_STR_MEDICO  = "MEDICO";
static const char *ROL_STR_PACIENTE= "PACIENTE";

void usuarios_init(Usuarios *u) {
	if (!u) return;
	u->count = 0;
}

static RolUsuario rol_from_str(const char *s) {
	if (!s) return ROL_PACIENTE;
	if (strcmp(s, ROL_STR_ADMIN)==0) return ROL_ADMIN;
	if (strcmp(s, ROL_STR_MEDICO)==0) return ROL_MEDICO;
	return ROL_PACIENTE;
}

static const char* rol_to_str(RolUsuario r) {
	switch (r) {
	case ROL_ADMIN: return ROL_STR_ADMIN;
	case ROL_MEDICO: return ROL_STR_MEDICO;
	default: return ROL_STR_PACIENTE;
	}
}

bool usuarios_agregar(Usuarios *u, Usuario usr) {
	if (!u) return false;
	if (u->count >= MAX_USUARIOS) return false;
	if (usuarios_buscar_por_id(u, usr.id)) return false;
	if (usuarios_buscar_por_usuario(u, usr.usuario)) return false;
	u->arr[u->count++] = usr;
	return true;
}

Usuario *usuarios_buscar_por_id(Usuarios *u, int id) {
	if (!u) return NULL;
	for (int i = 0; i < u->count; ++i) {
		if (u->arr[i].id == id) return &u->arr[i];
	}
	return NULL;
}

Usuario *usuarios_buscar_por_usuario(Usuarios *u, const char *usuario) {
	if (!u || !usuario) return NULL;
	for (int i = 0; i < u->count; ++i) {
		if (strcmp(u->arr[i].usuario, usuario) == 0) return &u->arr[i];
	}
	return NULL;
}

bool usuarios_eliminar(Usuarios *u, int id) {
	if (!u) return false;
	for (int i = 0; i < u->count; ++i) {
		if (u->arr[i].id == id) {
			for (int j = i; j < u->count - 1; ++j) u->arr[j] = u->arr[j+1];
			u->count--;
			return true;
		}
	}
	return false;
}

void usuarios_listar_tabla(const Usuarios *u) {
	if (!u) return;
	printf("Tipo|Nombre|Contraseña|Especialidad|Edad\n");
	for (int i = 0; i < u->count; ++i) {
		const Usuario *x = &u->arr[i];
		const char *tipo = rol_to_str(x->rol);
		const char *esp = (x->rol==ROL_MEDICO) ? x->especialidad : "vacío";
		printf("%s|%s|%s|%s|%d\n", tipo, x->nombre, x->clave, esp, x->edad);
	}
}

Usuario *usuarios_login(Usuarios *u, const char *usuario, const char *clave) {
	if (!u || !usuario || !clave) return NULL;
	for (int i = 0; i < u->count; ++i) {
		Usuario *x = &u->arr[i];
		if (strcmp(x->usuario, usuario)==0 && strcmp(x->clave, clave)==0) return x;
	}
	return NULL;
}

int usuarios_guardar_txt(const char *ruta, const Usuarios *U) {
	if (!ruta || !U) return -1;
	FILE *f = fopen(ruta, "w");
	if (!f) return -2;
	fprintf(f, "# Medic_P&G Usuarios v1\n");
	for (int i = 0; i < U->count; ++i) {
		const Usuario *x = &U->arr[i];
		fprintf(f, "%s|%s|%s|%s|%s|%d\n",
				rol_to_str(x->rol), x->nombre, x->usuario, x->clave,
				(x->rol==ROL_MEDICO? x->especialidad : "vacío"), x->edad);
	}
	fclose(f);
	return 0;
}

int usuarios_cargar_txt(const char *ruta, Usuarios *U) {
	if (!ruta || !U) return -1;
	FILE *f = fopen(ruta, "r");
	usuarios_init(U);
	if (!f) return -2; // no existe todavía
	char line[512];
	// cabecera
	if (!fgets(line, sizeof(line), f)) { fclose(f); return -3; }
	while (fgets(line, sizeof(line), f)) {
		// tipo|nombre|usuario|clave|especialidad|edad
		char tipo[16], nombre[64], usuario[32], clave[32], esp[32];
		int edad = 0;
		tipo[0]=nombre[0]=usuario[0]=clave[0]=esp[0]='\0';
		if (sscanf(line, "%15[^|]|%63[^|]|%31[^|]|%31[^|]|%31[^|]|%d",
				   tipo, nombre, usuario, clave, esp, &edad) == 6) {
			Usuario u;
			u.id = U->count + 1; // no usamos ID persistente aquí
			strncpy(u.nombre, nombre, sizeof(u.nombre));
			strncpy(u.usuario, usuario, sizeof(u.usuario));
			strncpy(u.clave, clave, sizeof(u.clave));
			u.edad = edad;
			u.rol = rol_from_str(tipo);
			if (u.rol == ROL_MEDICO)
				strncpy(u.especialidad, esp, sizeof(u.especialidad));
			else
				u.especialidad[0] = '\0';
			usuarios_agregar(U, u);
		}
	}
	fclose(f);
	return 0;
}

void usuarios_asegurar_admin(Usuarios *U) {
	if (!U) return;
	Usuario *adm = usuarios_buscar_por_usuario(U, "admin007");
	if (adm) return;
	Usuario admin;
	admin.id = U->count + 1;
	strncpy(admin.nombre, "ADMIN", sizeof(admin.nombre));
	strncpy(admin.usuario, "admin007", sizeof(admin.usuario));
	strncpy(admin.clave, "0007", sizeof(admin.clave));
	admin.edad = 0;
	admin.rol = ROL_ADMIN;
	admin.especialidad[0] = '\0';
	usuarios_agregar(U, admin);
}

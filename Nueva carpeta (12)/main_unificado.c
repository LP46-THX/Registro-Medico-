#include <stdio.h>
#include <string.h>

#include "usuarios.h"
#include "medicos.h"
#include "pacientes.h"
#include "citas.h"
#include "reportes.h"
#include "QNOXP.h"
#include "recetas.h"

#define RUTA_USUARIOS "usuarios.txt"

/* ===== Utilidades básicas ===== */
static void leer_cadena(const char *msg, char *buf, size_t tam) {
	printf("%s", msg);
	if (fgets(buf, tam, stdin)) {
		buf[strcspn(buf, "\n")] = '\0';
	}
}

static int leer_entero(const char *msg) {
	int x;
	printf("%s", msg);
	scanf("%d", &x);
	getchar(); // limpiar buffer
	return x;
}

static void encabezado(const Usuario *u) {
	printf("\n=================================\n");
	printf(" Usuario: %s\n", u->nombre);
	printf("=================================\n");
}

/* ===== Funciones del sistema ===== */

static void crear_usuario(Usuarios *U) {
	printf("\n=== Crear usuario ===\n");
	printf("1) Médico\n2) Paciente\n");
	int tipo = leer_entero("Opción: ");
	if (tipo != 1 && tipo != 2) {
		printf("Tipo inválido.\n");
		return;
	}
	
	Usuario nu;
	nu.id = U->count + 1;
	
	leer_cadena("Nombre: ", nu.nombre, sizeof(nu.nombre));
	leer_cadena("Usuario (login): ", nu.usuario, sizeof(nu.usuario));
	leer_cadena("Contraseña: ", nu.clave, sizeof(nu.clave));
	
	int edad;
	do {
		edad = leer_entero("Edad: ");
	} while (edad < 0 || edad > 120);
	nu.edad = edad;
	
	if (tipo == 1) {
		nu.rol = ROL_MEDICO;
		leer_cadena("Especialidad: ", nu.especialidad, sizeof(nu.especialidad));
	} else {
		nu.rol = ROL_PACIENTE;
		nu.especialidad[0] = '\0';
	}
	
	if (!usuarios_agregar(U, nu)) {
		printf("Usuario no creado.\n");
		return;
	}
	
	printf("Usuario creado correctamente.\n");
}

static int medico_tiene_especialidad(const Usuarios *U, const char *medico, const char *esp) {
	for (int i = 0; i < U->count; i++) {
		if (U->arr[i].rol == ROL_MEDICO &&
			strcmp(U->arr[i].nombre, medico) == 0 &&
			strcmp(U->arr[i].especialidad, esp) == 0)
			return 1;
	}
	return 0;
}

/* ===== MAIN ===== */

int main(void) {
	Usuarios U;
	usuarios_init(&U);
	
	usuarios_cargar_txt(RUTA_USUARIOS, &U);
	usuarios_asegurar_admin(&U);
	usuarios_guardar_txt(RUTA_USUARIOS, &U);
	
	Usuario *actual = NULL;
	
	/* ===== MENÚ INICIAL ===== */
	while (!actual) {
		printf("\n=== MENÚ INICIAL ===\n");
		printf("1) Iniciar sesión\n");
		printf("2) Crear usuario\n");
		printf("3) Salir\n");
		
		int op = leer_entero("Seleccione: ");
		
		if (op == 1) {
			char user[32], clave[32];
			leer_cadena("Usuario: ", user, sizeof(user));
			leer_cadena("Contraseña: ", clave, sizeof(clave));
			actual = usuarios_login(&U, user, clave);
			if (!actual)
				printf("Credenciales inválidas.\n");
		} else if (op == 2) {
			crear_usuario(&U);
			usuarios_guardar_txt(RUTA_USUARIOS, &U);
		} else if (op == 3) {
			printf("Saliendo...\n");
			return 0;
		}
	}
	
	/* ===== MENÚ POR ROL ===== */
	int salir = 0;
	while (!salir) {
		encabezado(actual);
		
		if (actual->rol == ROL_ADMIN) {
			printf("1) Listar usuarios\n");
			printf("2) Guardar usuarios\n");
			printf("0) Cerrar sesión\n");
			int op = leer_entero("Seleccione: ");
			
			if (op == 1)
				usuarios_listar_tabla(&U);
			else if (op == 2) {
				usuarios_guardar_txt(RUTA_USUARIOS, &U);
				printf("Guardado.\n");
			} else if (op == 0)
				salir = 1;
		} else {
			printf("0) Cerrar sesión\n");
			leer_entero("Seleccione: ");
			salir = 1;
		}
	}
	
	usuarios_guardar_txt(RUTA_USUARIOS, &U);
	printf("Aplicación finalizada.\n");
	return 0;
}

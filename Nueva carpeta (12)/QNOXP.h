
/*
Proyecto: Medic_P&G
Autores: Luis Posso y Gabriel Quinde
Descripción: Validaciones de fecha/hora y utilidades.
*/

#ifndef QNOXP_H
#define QNOXP_H

int qnoxp_validar_fecha_ddmmaaaa(const char *fecha); // DD/MM/AAAA
int qnoxp_validar_hora_hhmm(const char *hora);       // HH:MM
int qnoxp_leap(int year);                            // bisiesto: 1 sí, 0 no

#endif /* QNOXP_H */

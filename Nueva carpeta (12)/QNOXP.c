
/*
Proyecto: Medic_P&G
Autores: Luis Posso y Gabriel Quinde
Descripción: Validaciones de fecha/hora con chequeo estricto.
*/

#include "QNOXP.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

int qnoxp_leap(int y) {
	if (y%400==0) return 1;
	if (y%100==0) return 0;
	return (y%4==0);
}

static int solo_numeros_y_sep(const char *s, char sep) {
	if (!s) return 0;
	for (int i = 0; s[i]; ++i) {
		if (s[i]==sep) continue;
		if (!isdigit((unsigned char)s[i])) return 0;
	}
	return 1;
}

int qnoxp_validar_fecha_ddmmaaaa(const char *f) {
	if (!f || strlen(f)!=10) return -1;
	if (f[2]!='/' || f[5]!='/') return -2;
	if (!solo_numeros_y_sep(f, '/')) return -3;
	int d = (f[0]-'0')*10 + (f[1]-'0');
	int m = (f[3]-'0')*10 + (f[4]-'0');
	int y = (f[6]-'0')*1000 + (f[7]-'0')*100 + (f[8]-'0')*10 + (f[9]-'0');
	if (m<1 || m>12) return -4;
	if (d<1) return -5;
	int mdays = 31;
	if (m==4||m==6||m==9||m==11) mdays = 30;
	else if (m==2) mdays = qnoxp_leap(y) ? 29 : 28;
	if (d>mdays) return -6;
	return 0;
}

int qnoxp_validar_hora_hhmm(const char *h) {
	if (!h || strlen(h)!=5) return -1;
	if (h[2]!=':') return -2;
	if (!solo_numeros_y_sep(h, ':')) return -3;
	int hh = (h[0]-'0')*10 + (h[1]-'0');
	int mm = (h[3]-'0')*10 + (h[4]-'0');
	if (hh<0 || hh>23) return -4;
	if (mm<0 || mm>59) return -5;
	return 0;
}

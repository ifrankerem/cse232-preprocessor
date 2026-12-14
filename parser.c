#include <string.h>
#include <ctype.h>
#include "pp.h"

#define MAX_OPS 5

static const char *skip_ws(const char *s)
{
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n')
        s++;
    return s;
}

static int at_end(const char *s)
{
    return *skip_ws(s) == '\0';
}

static int expect(const char **s, char c)
{
    *s = skip_ws(*s);
    if (**s != c)
        return -1;
    (*s)++;
    return 0;
}

static int read_name(const char **s, char *dst)
{
    const char *p = skip_ws(*s);
    int len = 0;

    if (!isalpha((unsigned char)*p) && *p != '_')
        return -1;
    while (isalnum((unsigned char)p[len]) || p[len] == '_')
        len++;
    if (len >= NAME_LEN)
        return -1;
    memcpy(dst, p, len);
    dst[len] = '\0';
    *s = p + len;
    return 0;
}

static int read_number(const char **s, int *val)
{
    const char *p = skip_ws(*s);
    int n = 0;

    if (!isdigit((unsigned char)*p))
        return -1;
    while (isdigit((unsigned char)*p)) {
        n = n * 10 + (*p - '0');
        if (n > 100000)
            return -1;
        p++;
    }
    *val = n;
    *s = p;
    return 0;
}

static int read_operand(const char **s, char *dst)
{
    const char *p = skip_ws(*s);
    int len = 0;

    if (!isdigit((unsigned char)*p))
        return read_name(s, dst);
    while (isdigit((unsigned char)p[len]))
        len++;
    if (len >= NAME_LEN || isalpha((unsigned char)p[len]) || p[len] == '_')
        return -1;
    memcpy(dst, p, len);
    dst[len] = '\0';
    *s = p + len;
    return 0;
}

static int read_word(const char **s, char *dst, int size)
{
    const char *p = skip_ws(*s);
    int len = 0;

    while (p[len] != '\0' && !isspace((unsigned char)p[len]))
        len++;
    if (len == 0 || len >= size)
        return -1;
    memcpy(dst, p, len);
    dst[len] = '\0';
    *s = p + len;
    return 0;
}

static int read_value(const char **s, char *dst, int size)
{
    const char *p = skip_ws(*s);
    int len = 0;

    if (*p == '-')
        len++;
    if (!isdigit((unsigned char)p[len]))
        return -1;
    while (isdigit((unsigned char)p[len]))
        len++;
    if (len >= size)
        return -1;
    memcpy(dst, p, len);
    dst[len] = '\0';
    *s = p + len;
    return 0;
}

static int parse_target(const char **s, struct ParseTable *pt, int paren_required)
{
    if (read_name(s, pt->tablename) != 0)
        return -1;

    if (expect(s, '(') == 0) {
        if (read_name(s, pt->colnames[0]) != 0)
            return -1;
        if (expect(s, ')') != 0)
            return -1;
    } else if (paren_required) {		
        return -1;
    } else {
        if (read_name(s, pt->colnames[0]) != 0)
            return -1;
    }

    pt->ncolnames = 1;
    return 0;
}
static int parse_int(const char *s, struct ParseTable *pt)
{
    if (read_name(&s, pt->tablename) != 0 ||
        expect(&s, '(') != 0 ||
        read_number(&s, &pt->nrows) != 0 ||
        expect(&s, ',') != 0 ||
        read_number(&s, &pt->ncols) != 0 ||
        expect(&s, ')') != 0 ||
        expect(&s, ':') != 0) {
        return -1;
    }

    if (pt->nrows < 1 || pt->nrows > MAX_ROWS || pt->ncols < 1 || pt->ncols > MAX_COLS) {
        return -1;
    }

    while (1) {
        if (pt->ncolnames >= MAX_COLS) {
            return -1;
        }
        if (read_name(&s, pt->colnames[pt->ncolnames]) != 0) {
            return -1;
        }
        pt->ncolnames++;

        if (at_end(s)) {
            break;
        }
        s = skip_ws(s);
        if (*s == ',') {
            s++;
        }
    }

    if (pt->ncolnames != pt->ncols) {
        return -1;
    }

    return 0;
}

static int parse_read(const char *s, struct ParseTable *pt)
{
    if (read_name(&s, pt->tablename) != 0)
        return -1;
    if (expect(&s, '<') != 0)
        return -1;
    if (read_word(&s, pt->filename, sizeof pt->filename) != 0)
        return -1;
    if (at_end(s) == 0)
        return -1;

    return 0;
}

static int parse_print(const char *s, struct ParseTable *pt)
{
	if(read_name(&s, pt->tablename) != 0)
		return -1;
	if(at_end(s) == 0){
		return -1;
	}
	return 0;
}

static int parse_colref(const char *s, struct ParseTable *pt)
{
	if(parse_target(&s, pt, 1) != 0){
		return -1;
	}
	if(at_end(s) == 0){
		return -1;
	}
	return 0;	
}

static int parse_init(const char *s, struct ParseTable *pt)
{
	if(parse_target(&s, pt, 1) != 0){
		return -1;
	}
	if(expect(&s, '=') != 0){
		return -1;
	}
	if(read_value(&s, pt->value, sizeof pt->value) != 0){
		return -1;
	}
	if(at_end(s) == 0){
		return -1;
	}
	return 0;
}

static int parse_arith(const char *s, struct ParseTable *pt)
{
    int operatorNumber = 0;

    if (parse_target(&s, pt, 0) != 0) {
        return -1;
    }
    if (expect(&s, '=') != 0) {
        return -1;
    }
    if (read_operand(&s, pt->colnames[pt->ncolnames]) != 0) {
        return -1;
    }
    pt->ncolnames++;  

    while (!at_end(s)) {
        s = skip_ws(s);
        if (*s == '\0' || strchr("+-*/", *s) == NULL)
            return -1;
        if (operatorNumber >= MAX_OPS || pt->ncolnames >= MAX_COLS) {
            return -1;
        }
        pt->oper[operatorNumber++] = *s;  
        s++;
        if (read_operand(&s, pt->colnames[pt->ncolnames]) != 0) {
            return -1;
        }
        pt->ncolnames++;
    }

    return 0;
}

int parse_line(const char *line, struct ParseTable *pt)
{
    const char *s;
    int len = 0;

    memset(pt, 0, sizeof *pt);
    if (line == NULL)
        return -1;

    s = skip_ws(line);
    if (*s != '@')
        return -1;
    s = skip_ws(s + 1);

    while (isalpha((unsigned char)s[len]))
        len++;
    if (len == 0 || len >= (int)sizeof pt->directive)
        return -1;
    memcpy(pt->directive, s, len);
    s += len;

    if (strcmp(pt->directive, "int") == 0)
        return parse_int(s, pt);
    if (strcmp(pt->directive, "read") == 0)
        return parse_read(s, pt);
    if (strcmp(pt->directive, "print") == 0)
        return parse_print(s, pt);
    if (strcmp(pt->directive, "init") == 0)
        return parse_init(s, pt);
    if (strcmp(pt->directive, "colsum") == 0)
        return parse_colref(s, pt);
    if (strcmp(pt->directive, "colaver") == 0)
        return parse_colref(s, pt);
    if (strcmp(pt->directive, "arith") == 0)
        return parse_arith(s, pt);
    return -1;
}
#include <stdio.h>
#include <string.h>

int main(int argc, char *v[]) {
    if (argc < 3) return 1;

    // استخراج اسم المصفوفة تلقائياً من اسم الملف الأول (مثلاً tcc.exe -> tcc_bin)
    char var_name[100];
    char *base = strrchr(v[1], '\\');
    base = base ? base + 1 : v[1];
    strcpy(var_name, base);
    
    char *dot = strchr(var_name, '.');
    if (dot) *dot = 0; // حذف الامتداد
    strcat(var_name, "_bin"); // إضافة _bin تلقائياً

    FILE *in = fopen(v[1], "rb"), *out = fopen(v[2], "w");
    if (!in || !out) return 1;

    fprintf(out, "unsigned char %s[] = {", var_name);
    int c;
    while ((c = fgetc(in)) != EOF) fprintf(out, "%d,", c);
    fprintf(out, "};\n");

    fclose(in);
    fclose(out);
    return 0;
}

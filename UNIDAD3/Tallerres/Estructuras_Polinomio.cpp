#include <stdio.h>
#include <stdlib.h>
//REQ1
struct punto
{
    float x; 
    float y; 
};
//REQ2
struct poligono
{
    int nvert;              
    struct punto vert[100]; 
};

//REQ3
float area(struct poligono p);

int main(void)
{
    struct poligono p;
    int i;
//REQ4
    printf("Introduzca el numero de vertices:\n");
    scanf("%d", &p.nvert);
//REQ5
    printf("Introduzca los vertices de la forma siguiente x,y\n\n");
    for (i = 0; i < p.nvert; i++)
    {
        printf("Introduzca vertice %d\n", i + 1);
        scanf("%f,%f", &p.vert[i].x, &p.vert[i].y);

    }
//REQ6
    printf("\nEl area del poligono es:\t %f\n", area(p));

    return 0;
}


float area(struct poligono p)
{
    float area = 0;
    int i;
    int n = p.nvert;

    area = 0.5 * (p.vert[n - 1].x * p.vert[0].y - p.vert[0].x * p.vert[n - 1].y);
    for (i = 0; i < n - 1; i++)
    {
        area += 0.5 * (p.vert[i].x * p.vert[i + 1].y - p.vert[i + 1].x * p.vert[i].y);
    }

    return area;
}

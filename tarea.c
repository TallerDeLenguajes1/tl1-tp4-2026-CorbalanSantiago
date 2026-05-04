#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//estructuras

typedef struct Tarea
{
    int TareaID;    //Numérico autoincremental comenzando en 1000
    char *Descripcion; 
    int Duracion;   // entre 10 – 100
}Tarea;

typedef struct Nodo
{
    Tarea T;
    struct Nodo *Siguiente;
}Nodo;

//funciones

Nodo* crearTarea(int id);
void insertarTarea(Nodo **inicio, Nodo *nuevoNodo);
void moverTarea(Nodo **Pendientes, Nodo **Realizados);
void listarTareas(Nodo *inicio, char *titulo);
void liberarLista(Nodo *inicio);
void buscarTarea(Nodo *pendientes, Nodo *realizadas);

//main

int main()
{
    //creo los nodos
    Nodo *tareasPendientes = NULL;
    Nodo *tareasRealizadas = NULL;
    int idContador=1000;
    int continuar=1;    //bandera

    printf("carga de tareas pendientes\n");

    while(continuar) 
    {
        Nodo *nueva=crearTarea(idContador++);   //creo el nodo con la tarea
        insertarTarea(&tareasPendientes, nueva);    //lo inserto en la lista de pendientes 
        printf("\nquiere ingresar otra tarea? (1: Si | 0: No): ");
        scanf("%d", &continuar);
        while ((getchar()) != '\n'); 
    }
    //mostrar tareaas pendientes
    listarTareas(tareasPendientes,"pendientes");
    //mover de tareas pendientes a realizadas
    int realizar;
    printf("\nquiere marcar alguna tarea como realizada? (1: Si | 0: No): ");
    scanf("%d", &realizar);
    if(realizar) 
    {
        moverTarea(&tareasPendientes, &tareasRealizadas);
    }
    //mostrar tareas pendientes y realizadas
    listarTareas(tareasPendientes,"pendientes actualizadas");
    listarTareas(tareasRealizadas,"realizadas");
    //buscar tarea
    buscarTarea(tareasPendientes,tareasRealizadas);
    //libero memoria
    liberarLista(tareasPendientes);
    liberarLista(tareasRealizadas);
    return 0;
}

//desarrollo de funciones

Nodo* crearTarea(int id) 
{
    Nodo *nuevo=(Nodo*)malloc(sizeof(Nodo));
    char buff[200];
    nuevo->T.TareaID = id;
    printf("\nID Tarea: %d\n", id);
    printf("Ingrese descripcion: ");
    gets(buff);
    nuevo->T.Descripcion=(char*)malloc((strlen(buff)+1)*sizeof(char));
    strcpy(nuevo->T.Descripcion,buff);
    printf("Ingrese duracion (10-100): ");
    scanf("%d", &nuevo->T.Duracion);
    nuevo->Siguiente = NULL; 
    return nuevo;
}

void insertarTarea(Nodo **inicio, Nodo *nuevoNodo) 
{
    if(*inicio==NULL) 
    {
        *inicio=nuevoNodo;
    } 
    else 
    {
        Nodo *temp=*inicio;
        while(temp->Siguiente!=NULL) 
        {
            temp=temp->Siguiente;
        }
        temp->Siguiente=nuevoNodo;
    }
}

void moverTarea(Nodo **pendientes, Nodo **realizadas)
{
    int idBuscar;
    printf("\ntransferir la tarea a realizada\n");
    printf("ingrese el ID de la tarea que termino: ");
    scanf("%d", &idBuscar);

    Nodo *actual=*pendientes;
    Nodo *anterior=NULL;
    //lo busco en la lista de pendientes
    while(actual!=NULL&&actual->T.TareaID!=idBuscar) 
    {
        anterior=actual;
        actual=actual->Siguiente;
    }
    //si no esta vacio lo desengancho de la lista de pendientes
    if(actual!=NULL) 
    {
        if(anterior==NULL)      //primer nodo
        {
            *pendientes = actual->Siguiente;
        } 
        else        //nodo en el medio o al final
        {
            anterior->Siguiente = actual->Siguiente;
        }
        actual->Siguiente=NULL;
        insertarTarea(realizadas, actual);      //lo inserto en la lista de realizados
        printf("tarea %d movida con exito a Realizadas.\n", idBuscar);
    } 
    else 
    {
        printf("no se encontro la tarea con ID %d.\n", idBuscar);
    }
}

void listarTareas(Nodo *inicio, char *titulo)
{
    printf("\n\nlistado de tareas: %s\n\n", titulo);
    if(inicio==NULL)
    {
        printf("no hay tareas para mostrar en esta lista\n");
    }
    else
    {
        Nodo *temp=inicio;
        while(temp!=NULL)
        {
            printf("ID: %d\n",temp->T.TareaID);
            printf("descripcion: %s\n",temp->T.Descripcion);
            printf("duracion: %d\n\n",temp->T.Duracion);
            temp=temp->Siguiente;   //avanza al siguinte nodo
        }
    }
}

void liberarLista(Nodo *inicio) 
{
    Nodo *temp;
    while(inicio!=NULL) 
    {
        temp=inicio;         // Guardo el nodo actual
        inicio=inicio->Siguiente; // Avanza al siguiente antes de borrar
        free(temp->T.Descripcion);      //libero memoria de la descripcion
        free(temp);     //libero el nodo
    }
}

void buscarTarea(Nodo *pendientes, Nodo *realizadas) 
{
    int opcion;
    char palabra[50];
    int idBuscado;
    int encontrado = 0;
    printf("\nbusqueda de tareas\n");
    printf("1. Buscar por ID\n");
    printf("2. Buscar por palabra clave\n");
    do
    {
        printf("seleccione una opcion: ");
        scanf("%d", &opcion);
        while (getchar() != '\n');
    } while (opcion<1||opcion>2);   
    if(opcion == 1) 
    {
        printf("Ingrese el ID a buscar: ");
        scanf("%d", &idBuscado);  
        //busca en pendientes
        Nodo *temp=pendientes;
        while (temp!=NULL) 
        {
            if(temp->T.TareaID==idBuscado) 
            {
                printf("\ntarea pendiente | ID: %d | Desc: %s | Duracion: %d\n", temp->T.TareaID, temp->T.Descripcion, temp->T.Duracion);
                encontrado=1;
            }
            temp=temp->Siguiente;
        }
        // busca en realizadas
        temp = realizadas;
        while (temp != NULL) 
        {
            if (temp->T.TareaID==idBuscado) 
            {
                printf("\ntarea realizada | ID: %d | Desc: %s | Duracion: %d\n", temp->T.TareaID, temp->T.Descripcion, temp->T.Duracion);
                encontrado=1;
            }
            temp = temp->Siguiente;
        }

    } 
    else if(opcion==2) 
    {
        printf("Ingrese la palabra clave: ");
        gets(palabra);
        // Busca en pendientes
        Nodo *temp=pendientes;
        while(temp!=NULL) 
        {
            if (strstr(temp->T.Descripcion, palabra)!=NULL) 
            {
                printf("\ntarea pendiente | ID: %d | Desc: %s | Duracion: %d\n", temp->T.TareaID, temp->T.Descripcion, temp->T.Duracion);
                encontrado=1;
            }
            temp=temp->Siguiente;
        }
        // Busca en realizadas
        temp=realizadas;
        while(temp!=NULL) 
        {
            if(strstr(temp->T.Descripcion, palabra)!=NULL) 
            {
                printf("\ntarea realizada | ID: %d | Desc: %s | Duracion: %d\n", temp->T.TareaID, temp->T.Descripcion, temp->T.Duracion);
                encontrado=1;
            }
            temp=temp->Siguiente;
        }
    }
    if(!encontrado) 
    {
        printf("\nno se encontraron coincidencias.\n");
    }
}
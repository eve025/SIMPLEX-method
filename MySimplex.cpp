#include<stdio.h>
#include<stdlib.h> 
#include <string.h>

//Declaracion de funciones 
void max();
void min();
void leermat();
void impmat();
void impEC();
void formaEst();
void generarBase();
void resolver();
void PC();
void imprimirResultado();
void verificarTipo();

//Variables usadas
int i, j, xn, MaxMin, NuevoProblema=1, Restricciones;
int Igualdad[100];
int x[100][100];
float b[100];
int simbolo;
char signo[3];
int renglonRest=1; //renglon de las restricciones
int artificial;
int base = 0;
int tipo;

main(){
	
 	printf("\n\nEQUIPO 4.");
	printf("\n\nPrograma que resuelve problemas de programacion lineal por el metodo SIMPLEX.");
    while(NuevoProblema==1){
    	
    	printf("\n\nLa funcion a resolver se desea maximizar o minimizar?, ingrese una opcion: 1.-Maximizar  2.-Minimizar \n\n");
    	scanf("%d", &MaxMin);
	
    	while(MaxMin != 1 && MaxMin != 2) {  //Este while solamente evalua que no se pongan numeros distintos a 1 o 2
    		system("cls");
            printf("Introduce solamente 1 si deseas Maximizar o 2 si deseas Minimizar la funcion: ");
            scanf("%d", &MaxMin);
        }
		
		max();
		//verificarTipo();//Verificando el que tipo de solucion que tiene el problema resuelto ------------------------------------------------------REVISAR
		
    	printf("\n\nDeseas evaluar otro problema? 1.-Si   2.-No\n\n");
    	scanf("%d", &NuevoProblema);
	
    	while(NuevoProblema != 1 && NuevoProblema != 2) { //Este while solamente evalua que no se pongan numeros distintos a 1 o 2
    		system("cls");
            printf("Introduce solamente 1 si deseas evaluar un segundo problema o 2 si no es asi \n\n");
            scanf("%d", &NuevoProblema);
        
            if(NuevoProblema == 2){
        	
            	return 0;
     		}
        }
    }
}


//Funciones utilizadas
void max(){
	
	printf("\nIntroduce los datos de las variables\n\n");
	
        leermat();
        printf("\n");
        system("cls");
        printf("El conjunto de ecuaciones del problema descrito son las siguientes:\n\n");
        printf("  ");
    	impEC();
    	
    	if(MaxMin!=1){
			min(); //LLamada al procedimiento de cambio de signo por minimizacion
		}
		
    	printf("\n\nConvirtiendo a la forma estandar...");
    	formaEst();
        printf("\n\nConvirtiendo a la forma tabular... \n\n");
        
		if(base == 1){
			resolver();
		}else{
			generarBase(); //Agregando variables artificiales, y eliminando su coeficiente
			resolver();//utilizar metodo gauss jordan (operaciones de renglon, pivote y 0's en columna)
		}
		
}

void min(){// procedimiento cambio del signo de z

    	printf("\nDebido a que es un problema de minimizacion: min z = max -z ...");
    	
    	for(i=1;i<=xn;i++){
		    (x[i][0])=(x[i][0])*(-1); //Aqui es donde se cambian los signos
	    }
	    printf("\n\n  -");
    	impEC();
    	printf("\n");
		system("pause");
		system("cls");	
}

void leermat(){
	
	printf("Introduce la cantidad de variables presentes en la funcion (z= x1+x2+x3 ... +xn): ");
	scanf("%d", &xn);
	
	printf("\nIntroduce los coeficientes de las variables de la funcion a ");
	
	if(MaxMin==1){
		
		printf("maximizar \n");
	}
	
	else{
		
		printf("minimizar \n");
	}
	
	for(i=1;i<=xn;i++){
		printf("\n x[%d]=  ");
		scanf("%d", &x[i][0]);		
	}
	
	printf("\nIntroduce la cantidad de restricciones del problema: ");
	scanf("%d", &Restricciones);
	
	for(i=1;i<=Restricciones;i++){
		
		system("cls");
		
		printf("\nIntroduce los coeficientes de las variables de la restriccion %d\n",i);
		
		for(j=1;j<=xn;j++){	
			
	    	printf("\nIntroducir el valor de x[%d]: ", j);
	    	scanf("%d", &x[i][j]);
    	}
    	
    	printf("\nSelecciona el tipo de igualdad de la restriccion %d:  1.(<=) 2.(=) 3.(>=) :  ",i);
    	scanf("%d", &Igualdad[i]);
    	
    	while(Igualdad[i] != 1 && Igualdad[i] != 2 && Igualdad[i] != 3) { //Esta funcion solamente evalua que no se pongan numeros distintos a 1 o 2
    		system("cls");
            printf("\nSelecciona solamente 1,2 o 3 para el tipo de igualdad de la restriccion %d 1.(<=) 2.(=) 3.(>=) : \n\n", i);
            scanf("%d", &Igualdad[i]);
        }
        
        simbolo = Igualdad[i];
        switch(simbolo){  // PENDIENTE definir las variables artificiales s1 s2 e1 e2 dependiendo de la igualdad
        	
        	case 1:
        		strcpy(signo, "<=");
//        		printf(signo); haciendo prueba de que se el simbolo se guarda en la variable signo
        		break;
        		
        	case 2:
        		strcpy(signo, "=");
//        		printf(signo);
        		break;
        		
            case 3:
            	strcpy(signo, ">=");
//            	printf(signo);
            	break;
		}
    	
    	printf("\n\nIntroduce el valor de la igualdad de la restriccion %d: ",i);
    	scanf("%f", &b[i]);
	}
	
	return;
}

//Imprimir el problema en forma de ecuacion
void impEC(){
	printf("z = ");
	for(i=1;i<=xn;i++){
		
		if(x[i][0]>=1){ //Escribir signo(+) al ingresar un numero positivo
			if(x[i][0] > 0){
				printf(" + %dx[%d] ", x[i][0], i);
			}
		}else{
			printf("%dx[%d] ", x[i][0], i);
		}
	}
	

	printf("\n\n  S.A.");
	
	for(i=1;i<=Restricciones;i++){
		
		printf("\n");
		for(j=1;j<=xn;j++){
			
			if(j>1){ //Escribir signo(+) al ingresar un numero positivo
				if(x[i][j] > 0){
					printf(" + %dx[%d] ", x[i][j], j);
				}else{
					printf("  %dx[%d] ", x[i][j], j); //si es negativo se escribe el signo x default
				}
			}else{
				printf("  %dx[%d] ", x[i][j], j); //si es negativo se escribe el signo x default
			}
		
			if(j==xn){
				simbolo = Igualdad[i];
		        switch(simbolo){  // PENDIENTE definir las variables artificiales s1 s2 e1 e2 dependiendo de la igualdad
		        	
		        	case 1:
		        		strcpy(signo, "<=");
		//        		printf(signo); haciendo prueba de que se el simbolo se guarda en la variable signo	
		
		        		break;
		        		
		        	case 2:
		        		strcpy(signo, "=");
		//        		printf(signo);
		        		break;
		        		
		            case 3:
		            	strcpy(signo, ">=");
		//            	printf(signo);
		            	break;
				}
				
				printf("%s %.2f ",signo, b[i]); 
	    	}
		}
	}
	printf("\n");
	return;
}

//Imprimir el sistema en forma estandar(pasar las variables del lado izquierdo e igualar, se agregan o restan variables)
void formaEst(){
	printf("\n\n  z ");
//	analizar los signos de las posiciones del arreglo y cambiar su signo al contrario
	for(i=1;i<=xn;i++){
		int negativo[xn];
		int positivo[xn];
		if(x[i][0] > 0){
			positivo[i] = -x[i][0];
			printf(" %dx[%d]", positivo[i]), i;
		}else{
			negativo[i] = -x[i][0];
			printf(" + %dx[%d]", negativo[i], i);
		}
	}
		int artificial = 1;
		for(i=1;i<=Restricciones;i++){
			if(Igualdad[i] == 3){ //se resta variable
				//AL RESTAR UNA VARIABLE SE DEBE AGREGAR UNA VARIABLE "ARTIFICIAL"
				printf(" + 100A[%d] ", artificial);
				artificial++;
			}
		}	
	
	printf(" = 0 \n");
	//Restricciones en forma estandar, añadiendo o restando variables dependiendo del signo  
	printf("\n  S.A");
	artificial = 1;
	for(i=1;i<=Restricciones;i++){
		
		printf("\n");
		for(j=1;j<=xn;j++){
			
			if(j>1){ //Escribir signo(+) al ingresar un numero positivo
				if(x[i][j] > 0){
					printf(" + %dx[%d] ", x[i][j], j);
				}else{
					printf("  %dx[%d] ", x[i][j], j); //si es negativo se escribe el signo x default
				}
			}else{
				printf("  %dx[%d] ", x[i][j], j); //si es negativo se escribe el signo x default
			}
		}
		if(Igualdad[i] == 1){ //se agrega variable
			printf(" + S[%d] = %.2f", renglonRest, b[i]);  
		}
		else if(Igualdad[i] == 2){
			printf(" = %.2f", b[i]);
		}
		else if(Igualdad[i] == 3){ //se resta variable
			//AL RESTAR UNA VARIABLE SE DEBE AGREGAR UNA VARIABLE "ARTIFICIAL"
			printf(" - e[%d] + A[%d] = %.2f", renglonRest, artificial, b[i]);
		}
		renglonRest++; //la variable s1 DEBE PODER AUMENTAR SEGUN EL RENGLON donde se encuentre
		artificial++;
	}
		printf("\n");
	
		return;
}

//Imprimir tabla simplex
void impmat(){
	int pc = 0;
	printf("La tabla resultante de los datos es la siguiente:\n");
	//CREANDO ENCABEZADO DE LA TABLA
	printf("\n\t\t");
	printf("| Z |");
	for(i=1;i<=xn;i++){
		printf(" x[%d] |", i);
	}
	renglonRest = 1;artificial=1;
	for(i=1;i<=Restricciones;i++){
	 	//contar cuantas signos de restricciones
		if(Igualdad[i] == 1){ //en caso de haber agregado una variable
			printf("  S[%d] |", renglonRest);  
		}
		else if(Igualdad[i] == 3){ //en caso de haber restado una variable
			printf(" e[%d] | A[%d] |", renglonRest, artificial);
		}
		renglonRest++; //la variable s1 AUMENTA SEGUN EL RENGLON donde se encuentre
		artificial++;
	}
	for(i=1;i<=xn;i++){
		if(i==xn){
			printf("b |");
		}
	}
	printf(" PC | B |");
	
	//imprimiendo los coeficientes en cada renglon
	printf("\nRENGLON 0\t");
	printf("| 1 |"); //coeficiente funcion objetivo
	
	for(i=1;i<=xn;i++){
			printf("  %d  |", -x[i][0]);		//coeficientes funcion objetivo,  se cambia el signo
	}
	renglonRest = 1; artificial=1;
	for(i=1;i<=Restricciones;i++){
	 	//contar cuantas signos de restricciones
	 	if(Igualdad[i] == 1){ //en caso de haber agregado una variable 
			printf("   0  | ");  //no se agrego en z
		}
		else if(Igualdad[i] == 3){ //en caso de haber restado una variable
			printf("  0  |  100 | "); //no se agrego en z, pero el coeficiente M grande si
		}
		else{
			for(i=1;i<=Restricciones;i++){ //si se queda igual se llena el renglon con 0's
				printf("   0   | ");
			}
		}
		renglonRest++; //la variable s1 DEBE PODER AUMENTAR SEGUN EL RENGLON donde se encuentre
		artificial++;	
	}
	
		
		if(pc != 0){
			PC(); //hacer la prueba cociente
		}
		
	printf("  0  |   |  Z  |");
	
	renglonRest = 1; artificial=1;
	
	for(i=1;i<=Restricciones;i++){
		printf("\nRENGLON %d\t", i);	
		printf("| 0 |"); //coeficiente funcion objetivo para renglon 1 en adelante
		
		for(j=1;j<=xn;j++){
			printf("  %d  |", x[i][j]);
		}
		
		//codigo para imprimir las variables agregadas o restadas
	 	if(Igualdad[i] == 1){ //en caso de haber agregado una variable se imprime su coeficiente
			printf("  1  | ");  //se cambia el signo
			for(i=2;i<=Restricciones;i++){
				printf("  0  |");
			}
		}
		
		//agrega 0's y 1's dependiendo de la fila??? segun yo 
		else if(i == 2){ //en caso de haber agregado una variable se imprime su coeficiente
			printf("  0  |  1  |");  //se cambia el signo
			for(i=2;i<=Restricciones;i++){
				printf("  0  |");
			}
		}
		else if(i == 3){ //en caso de haber agregado una variable se imprime su coeficiente
			printf("  0  |  0  |  1  |");  //se cambia el signo
			for(i=2;i<=Restricciones;i++){
				printf("  0  |");
			}
		}
		else if(i == 4){ //en caso de haber agregado una variable se imprime su coeficiente
			printf("  0  |  0  |  0  |  1  |");  //se cambia el signo
			for(i=2;i<=Restricciones;i++){
				printf("  0  |");
			}
		}
		
		//imprimir coeficientes variables artificiales
//		
//		....
		if(j==Restricciones){
			printf("  %.2f  |    |  S[%d]  |", b[i], renglonRest);
		}
		renglonRest++; //la variable s1 DEBE PODER AUMENTAR SEGUN EL RENGLON donde se encuentre
		artificial++;	
	}
	imprimirResultado(); //imprimir resultado de la tabla simplex
	// impriman el valor de cada variable (todas) incluyendo el valor de la función objetivo.
	return;
}

void verificarTipo(){
	switch(tipo){  //cambiar la variable tipo de acuerdo al tipo de solucion
    	case 1:
    		printf("\nSolucion optima");
    		break;
    		
    	case 2:
    		printf("\nSolucion multiple");
    		//Para la solución múltiple,  debe decir cuál sería la variable para entrar a la base para mostrar otra solución múltiple (no tienen que hacer la iteración) 
    		break;
    		
        case 3:
        	printf("\nSolucion no acotada");
        	//Para el caso de solución no acotada, debe imprimir la condición por la que se declara solución no acotada para este problema. 
        	break;
        case 4:
        	printf("\nSolucion no factible");
        	//Para el caso de solución no factible, debe imprimir la condición por la que se declara solución no factible para este problema. 
        	break;
	}
}


void PC(){
	
}

void imprimirResultado(){
	
}

void generarBase(){
	
}

void resolver(){
	PC();//Se realiza la prueba de cociente
	//Resolucion de matriz x gauss jordan: operaciones de renglon
	impmat();
	
}

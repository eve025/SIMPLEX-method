#include<stdio.h>
#include<stdlib.h> 
#include <string.h>
#include <iostream>

using namespace std;


//Declaracion de funciones 
void max();
void min();
void leermat();
void impmat();
void impEC();
void formaEst();
void gauss();
void verificarTipo();
void imprimirBase();
void IMPMAT();
void GENMAT();
void resetVariables();
void actualizar_base();

//Variables usadas
int i, j, k=1,l=1,Art=1, xn, MaxMin, NuevoProblema=1, Restricciones, simbolo, VarBase=1, columna, actbase=0;
int Igualdad[100];
int x[100][100];
int base = 0;
int tipo;
int s[100], e[100], B[100];
int BaseRn[100][100]; 
int BaseRnArt[100][100]; 
int renglonRest=1; //renglon de las restricciones
int artificial=1;
int menor=0;
int f,c,u,BC=0;
int NewBase[100],VARB[100];


float Matriz[100][100];
char BaseMat[100];

float b[100]; // valor de las restricciones (x1 + x2 = b[n])

char signo[3];
char ImpBase[50];


main(){
	
 	printf("\n\nEQUIPO 4."); 
	printf("\n\nPrograma que resuelve problemas de programacion lineal por el metodo SIMPLEX.");
    while(NuevoProblema==1){
    	
    	printf("\n\nLa funcion a resolver se desea maximizar o minimizar?, ingrese una opcion: 1.-Maximizar  2.-Minimizar:  ");
    	scanf("%d", &MaxMin);
	
    	while(MaxMin != 1 && MaxMin != 2) {  //Este while solamente evalua que no se pongan numeros distintos a 1 o 2
    		system("cls");
            printf("Introduce solamente 1 si deseas Maximizar o 2 si deseas Minimizar la funcion: ");
            scanf("%d", &MaxMin);
        }
		
		printf("\n");
		max();
		
		printf("\n\n");
		system("pause");
		system("cls");

		imprimirBase();
		
		printf("\nConvirtiendo a la forma tabular... \n\n");
        impmat();
		
		printf("\n\n");
		system("pause");
		system("cls");
		
		printf("\nA continuacion, se muestra la resolucion del problema utilizando el metodo simplex\n");
		IMPMAT();
		
		gauss();
		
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
        
        resetVariables();
    }
}

//100% FUNCIONAL
void leermat(){ //Esta funcion sirve para darle los datos de entrada al programa, como los valores de las variables, cantidad de restricciones, etc
	
	printf("Introduce la cantidad de variables presentes en la funcion (z= x1+x2+x3 ... +xn): ");
	scanf("%d", &xn);
	
	printf("\nIntroduce los coeficientes de las variables de la funcion a ");
	
	if(MaxMin==1){ //Esto solo imprime si se va a maximizar...
		
		printf("maximizar \n");
	}
	
	else{ // ... o minimizar
		
		printf("minimizar \n");
	}
	
	for(i=1;i<=xn;i++){ //En este caso se declara x como una matriz en donde 0 sera para la funcion z, y los demas corresponderan a cada restriccion (del 1 en adelante)
		printf("\n x[%d]=  ");
		scanf("%d", &x[i][0]);		
	}
	
	printf("\nIntroduce la cantidad de restricciones del problema: ");
	scanf("%d", &Restricciones);
	
	
	for(i=1;i<=Restricciones;i++){

		system("cls");
		
		printf("\nIntroduce los coeficientes de las variables de la restriccion %d\n",i);
		
		for(j=1;j<=xn;j++){	//La variable xn guarda el valor de la cantidad de x[n] que habra en el problema (x1,x2,x3 ... xn)
			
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
        		s[k]=k;
        		k++;
        		VarBase++;
        		ImpBase[VarBase]='s';
        		BaseRn[i][VarBase]=1; 
        		break;
        		
        	case 2:
        		strcpy(signo, "=");
        		BaseRn[i][VarBase]=2;
        		break;
        		
            case 3:
            	strcpy(signo, ">=");
            	e[l]=l;
            	l++;
            	BaseRnArt[i][Art]=4;
            	Art++;
            	VarBase++;
            	ImpBase[VarBase]='e';
            	BaseRn[i][VarBase]=3; 
            	break;
		}
    	printf("\n\nIntroduce el valor de la igualdad de la restriccion %d: ",i);
    	scanf("%f", &b[i]);
    	
	}
	
	GENMAT();
	
	return;
}

//100% FUNCIONAL
void max(){ // En caso de que la funcion se vaya a maximizar ...
	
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
}

//100% FUNCIONAL
void min(){ // ... o minimizar.

    	printf("\nDebido a que es un problema de minimizacion: min z = max -z ...");
    	
    	for(i=1;i<=xn;i++){ //Aqui es donde se cambian los signos
		    (x[i][0])=(x[i][0])*(-1); 
	    }
	    printf("\n\n Max - ");
    	impEC();
    	printf("\n");
		system("pause");
		system("cls");	
}

//100% FUNCIONAL
void impEC(){ //Imprimir el problema en forma de ecuaciones

	printf("z = "); //Imprimir la ecuacion a maximizar o minimizar
	for(i=1;i<=xn;i++){
		
		if(x[i][0]>1){ //Escribir signo(+) al ingresar un numero positivo
			if(x[i][0] > 0){
				printf(" + %dx[%d] ", x[i][0], i);
			}
		}else{ // Si el numero es negativo, su signo se escribe solo
			printf("%dx[%d] ", x[i][0], i);
		}
	}

	printf("\n\n  S.A."); //Imprimir las restricciones a las que esta sujeta la funcion
	
	for(i=1;i<=Restricciones;i++){
		
		printf("\n");
		for(j=1;j<=xn;j++){
			
			if(j>1){ //Escribir signo(+) al ingresar un numero positivo
				if(x[i][j] > 0){
					printf(" + %dx[%d] ", x[i][j], j);
				}else{
					printf("  %dx[%d] ", x[i][j], j); //si es negativo se escribe el signo por default
				}
			}else{
				printf("  %dx[%d] ", x[i][j], j); //si es negativo se escribe el signo por default
			}
		
			if(j==xn){
				simbolo = Igualdad[i];
		        switch(simbolo){
		        	
		        	case 1:
		        		strcpy(signo, "<=");		
		        		break;
		        		
		        	case 2:
		        		strcpy(signo, "=");
		        		break;
		        		
		            case 3:
		            	strcpy(signo, ">=");
		            	break;
				}
				
				printf("%s %.2f ",signo, b[i]); 
	    	}
		}
	}
	printf("\n");
	return;
}

//100% FUNCIONAL
void formaEst(){ //Imprimir el sistema en forma estandar(pasar las variables del lado derecho al izquierdo e igualar, se agregan o restan variables segun el simbolo)
	
	printf("\n\n  z ");
	
	for(i=1;i<=xn;i++){ // Igualar la funcion a maximizar o minimizar a cero
		int negativo[xn];
		int positivo[xn];
		
		if(x[i][0] > 0){
			positivo[i] = -x[i][0];
			printf(" %dx[%d]", positivo[i]), i;	
		}	
		else{
			negativo[i] = -x[i][0];
			printf(" + %dx[%d]", negativo[i], i);
		}
	}
	
		for(i=1;i<=Restricciones;i++){
			if(Igualdad[i] == 3){ // Cuando esta variable es =3, es cuando se resta la variable e[n]
				printf(" - 100A[%d] ", artificial); // AL RESTAR UNA VARIABLE SE DEBE AGREGAR UNA VARIABLE "ARTIFICIAL" (Metodo de la m grande)
				artificial++;
			}
		}	
	
	artificial=1;
	printf(" = 0 \n");
	
	printf("\n  S.A"); //Restricciones en forma estandar, añadiendo o restando variables dependiendo del signo
	
	k=1;
	l=1;
	 
	for(i=1;i<=Restricciones;i++){
		
		printf("\n");
		for(j=1;j<=xn;j++){
			
			if(j>1){
				if(x[i][j] > 0){
					printf(" + %dx[%d] ", x[i][j], j);  // Escribir signo(+) al ingresar un numero positivo
				}else{
					printf("  %dx[%d] ", x[i][j], j); // Si es negativo se escribe el signo x default
				}
			}else{
				printf("  %dx[%d] ", x[i][j], j); // Si es negativo se escribe el signo x default, si es el primer positivo no se necesita imprimir un "+"
			}
		}
		
		if(Igualdad[i] == 1){ // Se agrega variable s[n]
			printf(" + S[%d] = %.2f", k, b[i]);
			k++;  
		}
		else if(Igualdad[i] == 2){
			printf(" = %.2f", b[i]);
		}
		else if(Igualdad[i] == 3){ // Se resta variable e[n]
			//AL RESTAR UNA VARIABLE SE DEBE AGREGAR UNA VARIABLE "ARTIFICIAL"
			printf(" - e[%d] + A[%d] = %.2f", l, l, b[i]);
			l++;
		}
		
		renglonRest++; //la variable s[n] y e[n] DEBEN PODER AUMENTAR SEGUN EL RENGLON donde se encuentren
		artificial++;
	}
		printf("\n");
		return;
}

//100% FUNCIONAL  AUNQUE NO SE SI DONDE PUSE LA E EN LA BASE DEBERIAN IR LAS AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
void imprimirBase(){
	
	printf("\n\n La base del problema actual es la siguiente:\n");
	
	printf("\n      z  ");
	
	k=1;
	l=1;
	
	for(i=2;i<=VarBase;i++){ //Empieza en 2 porque ImpBase[1] corresponde a Z
	    
		if(ImpBase[i]=='s'){
			printf("   %c", ImpBase[i]);
			printf("[%d]",s[k]);
			k++;
		}
		else if(ImpBase[i]=='e'){
			printf("   A", ImpBase[i]);
			printf("[%d]",e[l]);
			l++;
		}
	}
	
	for(i=1;i<=VarBase;i++){
		
		printf("\n   ");
		
		for(j=0;j<VarBase;j++){
			
			if(j==0){
				
				if(j==0 && i==1){
					printf("|  1  |");
				}
				else{
					printf("|  0  |");
				}
			}
			else{
				if(j==i-1){
					printf("|  1  |");
				}
				else{
					printf("|  0  |");
				}
			}
		}
	}
	
	printf("\n\n");
}

//100% FUNCIONAL
void impmat(){ //Imprimir tabla simplex
	int pc = 0;
	
	k=1;
	l=1;
	
	printf("La tabla resultante de los datos es la siguiente:\n");
	
	printf("\n\t    "); //Crear el encabezado de la tabla
	printf("|  z  |"); // Primero es z
	
	for(i=1;i<=xn;i++){ // Segundo, la cantidad e variables x[n]
		printf(" x[%d] |", i); 
	}
	
	for(i=2;i<=VarBase;i++){ // Tercero, las variables s[n]
		if(ImpBase[i]=='s'){
			printf(" %c", ImpBase[i]);
			printf("[%d] |",s[k]);
			k++;
		}
		else if(ImpBase[i]=='e'){
			printf(" %c", ImpBase[i]);
			printf("[%d] |",e[l]);
			l++;
		}
	}
	
	l=1;
	
	for(i=2;i<=VarBase;i++){ // Quinto, las variables A[n]
		if(ImpBase[i]=='e'){
			printf("  A");
			printf("[%d] |",e[l]);
			l++;
		}
	}
	
	printf("    b    |  PC  |   B   |"); // Finalmente el valor actual de la base, la prueba de cociente y la base
	
	// Imprimir los coeficientes en cada renglon
	
	printf("\nF.Objetivo  ");
	printf("|  1  |"); // Coeficiente de z	
	
	for(i=1;i<=xn;i++){ // Coeficientes funcion objetivo,  se cambia el signo al convertir en forma estándar
			
			if(x[i][0]>=100){  // Estos condicionales son unicamente para que en la matriz se respeten los espacios
				printf(" %d |",-x[i][0]);
			}	
			else if(x[i][0]>=10){
				printf("  %d |",-x[i][0]);
			}	
			else if(x[i][0]>=0){
				printf("   %d |",-x[i][0]);
			}
			else if(-100>=x[i][0]){
				printf("  %d |",-x[i][0]);
			}
			else if(-10>=x[i][0]){
				printf("   %d |",-x[i][0]);
			}
			else if(0>=x[i][0]){
				printf("    %d |",-x[i][0]);
			}	
	}
	
	l=1;
	
	for(i=1;i<=Restricciones;i++){ // Contar cuantas signos de restricciones
	 	
	 	if(Igualdad[i] == 1){ //en caso de haber agregado una variable 
			printf("   0  |");  //no se agrego en z
		}
		
		if(Igualdad[i] == 3){ //en caso de haber restado una variable
			printf("   0  |"); //no se agrego en z, pero el coeficiente M grande si
			l++;
		}
	}
	
	for(i=1;i<l;i++){ // Se rellena con 100 las variables artificiales A[n]
		printf(" -100  |");
	}
			
	printf("    0    |  NA  |   Z   |"); // Se termina de rellenar lo que corresponde al valor de la base, prueba de cociente y la base, que es z
	
	int k1=1,l1=1; // Estas son dos variables medio random, nada mas sirven para al final poder imprimir s[n] y e[n] en B-----------------------------------------------
	
	for(i=1;i<=Restricciones;i++){
		
		printf("\n      R[%d]  |  0  |",i);
		
		for(j=1;j<=xn;j++){ // Primero se imprimen los coeficientes de las variables x[n]
			
						
			if(x[i][j]>=100){  // Estos condicionales son unicamente para que en la matriz se respeten los espacios
				printf("  %d |",x[i][j]);
			}	
			else if(x[i][j]>=10){
				printf("   %d |",x[i][j]);
			}	
			else if(x[i][j]>=0){
				printf("    %d |",x[i][j]);
			}
			else if(-100>=x[i][j]){
				printf(" %d |",x[i][j]);
			}
			else if(-10>=x[i][j]){
				printf("  %d |",x[i][j]);
			}
			else if(0>=x[i][j]){
				printf("   %d |",x[i][j]);
			}	
		}
				
		for (j=2;j<=VarBase;j++) { // Recorrer las variables generadas en la forma estandar (s[n] y e[n])

            if(Igualdad[i]==1 && BaseRn[i][j]==1){
            	printf("   1  |");
			}
			
			else if(Igualdad[i]==3 && BaseRn[i][j]==3){
            	printf("  -1  |");
			}
			
			else{
				printf("   0  |");
			}
			
        }
		
		for(j=1;j<Art;j++){ // Se rellena con 1 las variables artificiales A[n] que esten asociadas a e[n]
		
		    if(Igualdad[i]==3){
		    	
            	if(BaseRnArt[i][j]==4){
            		printf("    1  |");
				}
				
				else{
					printf("    0  |");
				}	
			}
			
			else{
		    	printf("    0  |");
			}

	    }
		
		
		if(b[i]>=100){  // Estos condicionales son unicamente para que en la matriz se respeten los espacios, corresponden al valor de la base
			printf("  %.2f |",b[i]);
		}	
		else if(b[i]>=10){
			printf("   %.2f |",b[i]);
		}	
		else if(b[i]>=0){
			printf("    %.2f |",b[i]);
		}
		else if(-100>=b[i]){
			printf(" %.2f |",b[i]);
		}
		else if(-10>=b[i]){
			printf("  %.2f |",b[i]);
		}
		else if(0>=b[i]){
			printf("   %.2f |",b[i]);
		}	
		
		printf("      |"); // Espacio en blanco para prueba del cociente
	   	
	    if(Igualdad[i]==1){ // Estos condicionales imprimeb la base en la ultima columna
			printf("  s[%d] |",k1);
	    	k1++;
		}
		else if(Igualdad[i]==3){ 
		    printf("  A[%d] |",l1);
	    	l1++;
		}
		else{
    		printf("       |");	
	    }
			
	}
	
	return;
}	

void GENMAT(){
	
	for(i=1;i<=(xn+VarBase+Art+1);i++){	// Este for rellena en la linea de z de la matriz que se usara en gauss	
		
		if(i==1){
			Matriz [1][i]=1;
		}
		else if(i==(xn+VarBase+Art+1) || i==(xn+VarBase+Art)){
			Matriz [1][i]=0;
		}
		else if(i<=xn+1){
			Matriz[1][i]=(x[i-1][0])*(-1);
		}
		else if(i<=xn+VarBase){
			Matriz [1][i]=0;	
		}
		else {
			Matriz [1][i]=-100;
		}
		
	}
	
	for(i=2;i<=Restricciones+1;i++){
		
		for(j=1;j<=(xn+VarBase+Art+1);j++){
			
			if(j==1){ // En la matriz, la primera fila que corresponde a z siempre es 0 
				Matriz[i][j]= 0; 
			}
			else if(j==(xn+VarBase+Art)){ // La antepenultima fila corresponde al valor de la base
				Matriz[i][j]= b[i-1];
			}
			else if(1<j && j<=(xn+1)){ // Aqui se imprime el valor de las variables x[n]
				Matriz[i][j]= x[i-1][j-1];
			}
			
			else if((xn+1)<j && j<=(xn+VarBase)){ //Aqui se imprime si es 1 o 0 en las variables s[n] y e[n]
				
				if(Igualdad[i-1]==1){
					
					if(BaseRn[i-1][j-xn]==1){ 
						Matriz[i][j]= 1;
					}
	    		}
			
	       		else if(Igualdad[i-1]==2){
	    			Matriz[i][j]= 0;
	    		}
			
	    		else if(Igualdad[i-1]==3){
	    			
	    			if(BaseRn[i-1][j-xn]==3){
						Matriz[i][j]= -1;
					}	
	    		}
	    		
	    		else{
	    			Matriz[i][j]= 0;
				}
				
			}	
			else if(j==(xn+VarBase+Art+1)){ // La penultima fila corresponde a la prueba del cociente
			
				int u; // u representa j en la matriz

            	for(u=2;u<=(xn+1);u++){	// Este for selecciona los valores de x[n] de z y selecciona el menor
		
					if(Matriz[1][u]<menor){
						menor=Matriz[1][u];
						columna=u;
						c=u;
					}	
				}
	
				if(Matriz[i][columna]<0){ // Este condicional ira seleccionando la fila de la variable x[n] menor
					Matriz[i][xn+VarBase+Art+1]= 0;
				}
				else{
					Matriz[i][xn+VarBase+Art+1]= (Matriz[i][xn+VarBase+Art]) / (Matriz[i][columna]);
				}
		
					
			}
			else{ //Aqui se imprime si es 1 o 0 en las variables A[n]
				
				if(Igualdad[i-1]==3){		
	    			if(BaseRnArt[i-1][j-xn-VarBase]==4){
                		Matriz[i][j]=1;
		    		}	
				}
				else{
					Matriz[i][j]=0;
				}
			}
		}
	}
	
	k=1;
	l=1;
	
	for (i=1;i<=Restricciones+1;i++) { // Este arreglo almacena cuando una base es s o A en la primera impresion.
        if (i == 1) {
            BaseMat[i] = 'z';  // Se asigna 'z' para la primera posición
        } 
        else {
            if (Igualdad[i-1] == 1) {  // Si Igualdad[i-1] es 1, asigna 's' 
                BaseMat[i] = 's';
                k++;  
            } 
            else if (Igualdad[i-1] == 3) {  // Si Igualdad[i-1] es 3, asigna 'A' 
                BaseMat[i] = 'A';
                l++;  
            } 
            else {
                BaseMat[i] = ' ';  // Asigna un espacio en blanco si no es ni 's' ni 'e'
            }
        }
	}	    	
	
	return;

}

void IMPMAT(){
	
	l=1;
	k=1;
	
	printf("\n\t    "); //Crear el encabezado de la tabla
	printf("|     z    |"); // Primero es z
		
	for(i=1;i<=xn;i++){ // Segundo, la cantidad e variables x[n]
		printf("    x[%d]  |", i);
		NewBase[i+1]=i;
	}
	
	for(i=2;i<=VarBase;i++){ // Tercero, las variables s[n]
		if(ImpBase[i]=='s'){
			printf("    %c", ImpBase[i]);
			printf("[%d]  |",s[k]);
    		NewBase[i+xn]=k;
   			k++;
		}
		else if(ImpBase[i]=='e'){ // Cuarto, las variables e[n]
			printf("    %c", ImpBase[i]);
			printf("[%d]   |",e[l]);
			NewBase[i+xn]=l;
			l++;
		}
	}
	
	l=1;
	
	for(i=1+xn+VarBase;l<=Art;i++){
		NewBase[i]=l;
		l++;
	}
	
	l=1;
	
	for(i=2;i<=VarBase;i++){ // Quinto, las variables A[n]
		if(ImpBase[i]=='e'){
			printf("  A");
			printf(" [%d]  |",e[l]);
			l++;
		}
	}
	
	printf("     b    |     PC   |   B   |"); // Finalmente el valor actual de la base, la prueba de cociente y la base
	
	k=1;
	l=1;
	int o=1;
	
	for(i=1;i<=Restricciones+1;i++){
		
		printf("\n            |");
		
		for(j=1;j<=(xn+VarBase+Art+1);j++){ // Este for imprime la linea de z en la matriz a usar para el metodo gauss
			
			if(Matriz[i][j]>=100){  
	    		printf("  %.2f  |",Matriz[i][j]);
	    	}	
	    	else if(Matriz[i][j]>=10){
	    		printf("   %.2f  |",Matriz[i][j]);
	    	}	
	    	else if(Matriz[i][j]>=0){
	    		printf("    %.2f  |",Matriz[i][j]);
	     	}
	    	else if(-100>=Matriz[i][j]){
		    	printf(" %.2f  |",Matriz[i][j]);
    		}
	    	else if(-10>=Matriz[i][j]){
		    	printf("  %.2f  |",Matriz[i][j]);
    		}
	    	else if(0>=Matriz[i][j]){
		    	printf("   %.2f  |",Matriz[i][j]);
    		}
    		else if(Matriz[i][j]>=1000){  
	    		printf(" %.2f  |",Matriz[i][j]);
	    	}
      	}
      	
      	if(actbase==0){
      		
      		if(i==1){ // Este if imprime con cada iteracion el valor de la base
          		printf("   %c   |",BaseMat[i]);
	    	}
		
	    	else{
			
	    		if (Igualdad[i-1] == 1) {
                    printf("  %c[%d] |",BaseMat[i],k);
                    k++;  
                } 
                else if (Igualdad[i-1] == 3) {
                    printf("  %c[%d] |",BaseMat[i],l);
                    l++;  
                } 
                else {
                    printf("    %c  |",BaseMat[i],k);
                }
            }
        }
		
		else{
			
		    if(i==1){ // Este if imprime con cada iteracion el valor de la base
      	    	printf("   %c   |",BaseMat[i]);
	    	}
	    	
	    	else{
	    		
				if(BaseMat[i]=='x'){
					printf("  %c[%d] |",BaseMat[i],B[o]);
					o++;
				}
				
				else if(BaseMat[i]=='s'){
					printf("  %c[%d] |",BaseMat[i],B[o]);
					o++;
				}
				
				else if(BaseMat[i]=='e'){
					printf("  %c[%d] |",BaseMat[i],B[o]);
					o++;
				}
				
				else if(BaseMat[i]=='A'){
					printf("  %c[%d] |",BaseMat[i],B[o]);
					o++;
				}
				
				else{
					printf("       |");
				}
	    		
			}
	 		
		}	 
			 
   	}
   	
   	return;
   	
}

void resetVariables() { ///////////////////////////Es necesario comprobar que esto funcione
    // Reinicializando variables
    i = 0; j = 0; k = 1; l = 1; Art = 1; xn = 0; MaxMin = 0;
    Restricciones = 0; simbolo = 0; VarBase = 1; base = 0; tipo = 0; 
    renglonRest = 1; artificial = 1;

    // Reinicializar arreglos
    memset(Igualdad, 0, sizeof(Igualdad));  // Igualdad[100]
    memset(x, 0, sizeof(x));                // x[100][100]
    memset(s, 0, sizeof(s));                // s[100]
    memset(e, 0, sizeof(e));                // e[100]
    memset(BaseRn, 0, sizeof(BaseRn));      // BaseRn[100][100]
    memset(BaseRnArt, 0, sizeof(BaseRnArt)); // BaseRnArt[100][100]
    memset(Matriz, 0, sizeof(Matriz));      // Matriz[100][100]
    memset(b, 0, sizeof(b));                // b[100]
    memset(signo, 0, sizeof(signo));        // signo[3]
    memset(ImpBase, 0, sizeof(ImpBase));    // ImpBase[50]
}


void verificarTipo(){
	
	printf("La solucion del problema, es una ");

	switch(tipo){  //cambiar la variable tipo de acuerdo al tipo de solucion
    	case 1:
    		printf("solucion optima o factible \n\n");
    		break;
    		
    	case 2:
    		printf("solucion multiple ya que solamente 1 costo reducido entra en la base\n\n");
    		//Para la solución múltiple,  debe decir cuál sería la variable para entrar a la base para mostrar otra solución múltiple (no tienen que hacer la iteración) 
    		break;
    		
        case 3:
        	printf("solucion no acotada \n\n");
        	//Para el caso de solución no acotada, debe imprimir la condición por la que se declara solución no acotada para este problema. 
        	break;
        case 4:
        	printf("solucion no factible, la variable artificial esta en la base \ncon un valor mayor a 0 \n\n");
        	//Para el caso de solución no factible, debe imprimir la condición por la que se declara solución no factible para este problema. 
        	break;
	}
}


void gauss(){
	
	int GaussMenor, solucion=0, conteo=0;
	float factor,PCpivote, pivote;
	
	while(solucion==0){
		
		GaussMenor=0;
		
		for(i=2;i<=(xn+1+VarBase+Art);i++){
			
			if(Matriz[1][i]==-100){
				
				// Multiplicar la tercera fila por 100
				for (j = 1; j <= xn + VarBase + Art; j++) {		
				   Matriz[3][j] *= 100;
				}

				// Sumar la tercera fila a la primera fila
				for (j = 1; j <= xn + VarBase + Art; j++) {
    				Matriz[1][j] += Matriz[3][j];
    				
				}
				
				for (j = 1; j <= xn + VarBase + Art; j++) {
    				Matriz[3][j]/=100;
    				
				}
			}   
		}
	    
	    for(j=2;j<=(xn+1);j++){
	    	
	    	if(GaussMenor<Matriz[1][j]){
	    		
	    		printf("\n\n");
	    		IMPMAT();
	    		
	    		printf("\n\nLos costos reducidos son todos mayores a 0\n");
	    		
	    		printf("\n\nSolucion encontrada\n\n");
	    	    	tipo=4;  
	    	    	solucion=1;
	    	     	printf("\nLa solucion al problema es: ");
	    	     	verificarTipo();
	    	     	
	    	     	return;
			}
		}
	    
    	for(j=2;j<=(xn+1);j++){	// Este for selecciona los valores de x[n] de z, el +1 representa la primera linea donde z vale 1 inicialmente
				
	    	if(Matriz[1][j]<GaussMenor){ // Se busca el numero mas negativo dentro de la fila de z, diferente de 0
			
	    		GaussMenor=Matriz[1][j];
	    		c=j; // Se guarda la columna a la que pertenece la variable mas negativa
	    		PCpivote=Matriz[2][xn+VarBase+Art+1]; // Se guarda un termino (PC) con el que se haran evaluaciones de valor mas tarde
	    		f=2;
	    			    		
	    		while(PCpivote==0 && f<Restricciones+1){
	    			f++;
	    			PCpivote=Matriz[f][xn+VarBase+Art+1];
				}
	    	}
	    	
	    	if(j==xn+1 && GaussMenor==0){        
	    		 
	    		if(conteo<xn){
	    			printf("\n\nSolucion encontrada\n\n");
	    	    	tipo=2;  
	    	    	verificarTipo();
				}
				
				else if(conteo==xn){
					printf("\n\nSolucion encontrada\n\n");
	    	    	tipo=1;  
	    	    	verificarTipo();
				}
	    		
	    		
	    		solucion=1;
	    		printf("\nLa solucion al problema es: ");
	    		
	    		printf(" %.2f z = ",Matriz[1][xn+VarBase+Art]);
	    		
	    		
	    		for(i=2;i<=Restricciones+1;i++){
	    			
	    			if(BaseMat[i]=='x'){
	    				
	    				if(i==2){
	    					
	    					printf(" %d(%.2f) x[%d]",x[VARB[i]][0],Matriz[i][xn+VarBase+Art],VARB[i]);
					    	
						}
						
						else{
							
							printf(" + %d(%.2f) x[%d]",x[VARB[i]][0],Matriz[i][xn+VarBase+Art],VARB[i]);
							
					    }	
					}
				}
				printf("\n\n");
	    		system("pause");
	    		
	    		return;
			} 
	    	
    	}
		
		for(i=2;i<=Restricciones+1;i++){ // Ahora se evaluan las pruebas de cociente de la columna del elemento mas negativo
			
			if(Matriz[i][xn+VarBase+Art+1]<PCpivote && Matriz[i][xn+VarBase+Art+1]!=0){
				
				PCpivote=Matriz[i][xn+VarBase+Art+1];
				f=i;
			}
		}
		
		pivote= Matriz[f][c]; // ahora se ha identificado el pivote y se pueden generar ceros arriba y abajo
		
		if(pivote<=0){
	    	
	    	printf("\n No hay pivote para seleccionar");
	    	solucion=3;
		}
	
        for (j=1;j<=xn+VarBase+Art+1;j++) { // Normalizamos la fila del pivote (hacemos que el pivote sea 1)
            Matriz[f][j] = Matriz[f][j] / pivote;
        }
		
        for (i=f+1;i<=Restricciones+1;i++) { // Generamos ceros abajo del pivote
            factor=Matriz[i][c]; // Guardamos el factor que se usará para hacer el cero
            for (j=1;j<=xn+VarBase+Art;j++) {
                Matriz[i][j]=Matriz[i][j]-factor*Matriz[f][j];
            }
        }

        for (i=1;i<f;i++) { // Generamos ceros arriba del pivote
            factor=Matriz[i][c]; // Factor para hacer cero arriba del pivote
            for (j=1;j<=xn+VarBase+Art;j++) {
                Matriz[i][j] = Matriz[i][j]-factor*Matriz[f][j];
            }
        }
		
				
		for(i=2;i<=Restricciones+1;i++){//Prueba del cociente
			
			if(Matriz[i][c+1]<=0){
		    	
		    	Matriz[i][xn+VarBase+Art+1]=0;
		    	i++;
			}
			else{
				Matriz[i][xn+VarBase+Art+1]= (Matriz[i][xn+VarBase+Art]) / (Matriz[i][c+1]);

			}
    	}		
		
		actualizar_base(); // Actualizar la columna de la base con la nueva variable que entra
					
		printf("\n\n");
		
		IMPMAT();
		
		conteo++;

	}	
		
		return;
}

void actualizar_base(){
	
	actbase=1;
	
    if (1<c && c<=xn+1) { // Si el pivote está en las primeras `xn` columnas, corresponde a las variables x
        
        BC++;
		BaseMat[f]='x';
		B[BC]=NewBase[c];
		VARB[f]=NewBase[c];
    }
    
    else if (xn+1<c && c<=xn+VarBase+1) {     // Si el pivote está en las siguientes `VarBase` columnas, corresponde a las variables de holgura s
        
        if(Igualdad[f]==1){
        	BC++;
	    	BaseMat[f]='s';
	    	B[BC]=NewBase[c];
		}
		
		else{
			
		}

        
    }
    
    else if (1+xn+VarBase<c && c <=xn+VarBase+Art+1) { // Si el pivote está en las últimas `Art` columnas, corresponde a las variables artificiales A
        
        BaseMat[f]='A';
        B[BC]=NewBase[c];
    }
}















































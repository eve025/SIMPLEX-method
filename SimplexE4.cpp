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
void resolver();
void PC();
void gauss();
void imprimirResultado();
void verificarTipo();
void imprimirBase();
void IMPMAT();
void GENMAT();

//Variables usadas
int i, j, k=1,l=1,Art=1, xn, MaxMin, NuevoProblema=1, Restricciones, simbolo, VarBase=1;
int Igualdad[100];
int x[100][100];
int base = 0;
int tipo;
int s[100], e[100];
int BaseRn[100][100]; 
int BaseRnArt[100][100]; 
int renglonRest=1; //renglon de las restricciones
int artificial=1;

int Matriz[100][100];

float b[100]; // valor de las restricciones (x1 + x2 = b[n])

char signo[3];
char ImpBase[50];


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
		
		imprimirBase();
		
		printf("\nConvirtiendo a la forma tabular... \n\n");
        impmat();
		
		printf("\n\n");
		system("pause");
		system("cls");
		IMPMAT();
		
		/*if(base == 1){
			resolver();
		}else{
			generarBase(); //Agregando variables artificiales, y eliminando su coeficiente
			resolver();//utilizar metodo gauss jordan (operaciones de renglon, pivote y 0's en columna)
		}*/
		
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
        		BaseRn[i][VarBase]=1; ////ESTO ESTA EN PRUEBA
        		break;
        		
        	case 2:
        		strcpy(signo, "=");
        		BaseRn[i][VarBase]=2; ////ESTO ESTA EN PRUEBA
        		break;
        		
            case 3:
            	strcpy(signo, ">=");
            	e[l]=l;
            	l++;
            	BaseRnArt[i][Art]=4;
            	Art++;
            	VarBase++;
            	ImpBase[VarBase]='e';
            	BaseRn[i][VarBase]=3; ////ESTO ESTA EN PRUEBA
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
				printf(" + 100A[%d] ", artificial); // AL RESTAR UNA VARIABLE SE DEBE AGREGAR UNA VARIABLE "ARTIFICIAL" (Metodo de la m grande)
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

//80% FUNCIONAL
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
			
			if(x[i][0]<=0){
				printf("    %d |", -x[i][0]);
			}
			else{
				printf("   %d |", -x[i][0]);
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
		printf("  100  |");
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
	

 	
 	
	/*printf("\nLos valores de las variables son los siguientes: ...");
	printf("\n Z = 0");
	for(i=1;i<=xn;i++){
		printf("\n X[%d] = %d  |", i, x[i][j]);
	}
	for(i=1;i<=Restricciones;i++){
		if(j==Restricciones){
			printf("\n S[%d] = %.2f ", i, b[i]);
		}
		renglonRest++;artificial++;
 	}
	printf("\nResolviendo matriz por el metodo de gauss jordan...");
	*/
	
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
			Matriz[1][i]=x[i-1][0];
		}
		else if(i<=xn+VarBase){
			Matriz [1][i]=0;
		}
		else {
			Matriz [1][i]=100;
		}
		
	}
	
	////////////////////////////////////////
	
	
	
	for(i=2;i<=Restricciones+1;i++){
		
		for(j=1;j<=(xn+VarBase+Art+1);j++){
			
			if(j==1){ // En la matriz, la primera fila que corresponde a z siempre es 0 
				Matriz[i][j]= 0; 
			}
			
			else if(j==(xn+VarBase+Art)){ // La antepenultima fila corresponde al valor de la base
				Matriz[i][j]= b[i-1];
			}
			
			else if(j==(xn+VarBase+Art+1)){ // La penultima fila corresponde a la prueba del cociente
				Matriz[i][j]= 3; // lE PUSE VALOR CONSTANTE A TODAS PARA DEMOSTRAR QUE SE SELECCIONA CORRECTAMENTE ESTA COLUMNA,
				                //  FALTA PONER AQUI EL void PC()
			}
			
			else if(1<j && j<=(xn+1)){ // Aqui se imprime el valor de las variables x[n]
				Matriz[i][j]= x[i-1][j-1];
			}
			
			else if((xn+1)<j && j<=(xn+VarBase)){ //Aqui se imprime si es 1 o 0 en las variables s[n] y e[n]
				
				if(Igualdad[i-1]==1){
					
					if(BaseRn[i-1][j]==1){ /////////////////////A PARTIR DE AQUI ESTA MALLLLL TODO, HAY QUE ACOMODARLO 
						Matriz[i][j]= 1;
					}
	    			else{
	    				Matriz[i][j]= 0;
					}
	    		}
			
	       		else if(Igualdad[i-1]==2){
	    			Matriz[i][j]= 0;
	    		}
			
	    		else if(Igualdad[i-1]==3){
	    			
	    			if(BaseRn[i-1][j]==3){
						Matriz[i][j]= -1;
					}
	    			else{
	    				Matriz[i][j]= 0;
					}
	    		}
			}
			
			else{
				Matriz[i][j]= 99;  //Esta imprimira los 1 de las A[n]
				                  // lE PUSE VALOR CONSTANTE A TODAS PARA DEMOSTRAR QUE SE SELECCIONA CORRECTAMENTE ESTA COLUMNA,
			}
		}
	}
	

}

void IMPMAT(){
	
	l=1;
	k=1;
	
	printf("\n\t    "); //Crear el encabezado de la tabla
	printf("|   z   |"); // Primero es z
	
	for(i=1;i<=xn;i++){ // Segundo, la cantidad e variables x[n]
		printf("  x[%d] |", i); 
	}
	
	for(i=2;i<=VarBase;i++){ // Tercero, las variables s[n]
		if(ImpBase[i]=='s'){
			printf("  %c", ImpBase[i]);
			printf("[%d] |",s[k]);
			k++;
		}
		else if(ImpBase[i]=='e'){
			printf("  %c", ImpBase[i]);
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
	
	printf("   b   |   PC  |   B   |"); // Finalmente el valor actual de la base, la prueba de cociente y la base
		
	for(i=1;i<=Restricciones+1;i++){
		
		printf("\n            |");
		
		for(j=1;j<=(xn+VarBase+Art+1);j++){ // Este for imprime la linea de z en la matriz a usar para el metodo gauss
			
			if(Matriz[i][j]>=100){  
	    		printf("  %d  |",Matriz[i][j]);
	    	}	
	    	else if(Matriz[i][j]>=10){
	    		printf("   %d  |",Matriz[i][j]);
	    	}	
	    	else if(Matriz[i][j]>=0){
	    		printf("    %d  |",Matriz[i][j]);
	     	}
	    	else if(-100>Matriz[i][j]){
		    	printf(" %d  |",Matriz[i][j]);
    		}
	    	else if(-10>=Matriz[i][j]){
		    	printf("  %d  |",Matriz[i][j]);
    		}
	    	else if(0>=Matriz[i][j]){
		    	printf("   %d  |",Matriz[i][j]);
    		}
      	}
      	
      	if(i==1){
      		printf("    z  |");
			 }
		else{
			printf("  Base |");
		}
		
   	}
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
	printf("\nRealizando la prueba de cociente.....");
	//se debe dividir b emtre el valor mas negativo del renglon 0
//	renglonRest = 1; artificial=1;
//	int renglon;
//	for(renglon=1;renglon<=Restricciones;renglon++){
//		
//		for(j=1;j<=xn;j++){
//			printf("  %d  |", x[renglon][j]);
//		}
//		
//		
//		if(j==Restricciones){
//			printf("  %.2f  |    |  S[%d]  |", b[renglon], renglonRest);
//		}
//		renglonRest++;artificial++;
// 	}
}

void imprimirResultado(){
	
}

void resolver(){
	//PC();//Se realiza la prueba de cociente
	//impmat();
	//Resolucion de matriz x gauss jordan: operaciones de renglon
	//gauss();
	//imprimirResultado(); //imprimir resultado de la tabla simplex
	// impriman el valor de cada variable (todas) incluyendo el valor de la función objetivo.
	
	
}

void gauss(){
	
	
	
}



#include<stdio.h>
#include<stdlib.h> 

void leermat();
void impmat();

int i, j, xn, MaxMin, NuevoProblema=1, Restricciones, Igualdad;

int x[100][100];
float b[100];

main(){
 
	printf("\n\nPrograma que resuelve problemas de programacion lineal por el metodo SIMPLEX.");
    
    while(NuevoProblema==1){
    	
    	printf("\n\nLa funcion a resolver se desea maximizar o minimizar?: 1.-Maximizar  2.-Minimizar \n\n");
    	scanf("%d", &MaxMin);
	
    	while(MaxMin != 1 && MaxMin != 2) {  //Esta funcion solamente evalua que no se pongan numeros distintos a 1 o 2
    		system("cls");
            printf("Introduce solamente 1 si deseas Maximizar o 2 si deseas Minimizar la funcion: ");
            scanf("%d", &MaxMin);
        }
	
    	printf("\nIntroduce los datos de las variables\n\n");
		
		
		
        leermat();
    
        printf("\nLa tabla resultante de los datos es la siguiente: \n\n");
     
        impmat();
		
    	printf("\n\nDeseas evaluar otro problema? 1.-Si   2.-No\n\n");
    	scanf("%d", &NuevoProblema);
	
    	while(NuevoProblema != 1 && NuevoProblema != 2) { //Esta funcion solamente evalua que no se pongan numeros distintos a 1 o 2
    		system("cls");
            printf("Introduce solamente 1 si deseas evaluar un segundo problema o 2 si no es asi \n\n");
            scanf("%d", &NuevoProblema);
        
            if(NuevoProblema == 2){
        	
            	return 0;
     		}
        }
    
    
    
    
    }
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
		
		printf("\n x[%d]=  ", i);
		scanf("%d", &x[i][0]);		
	}
	
	printf("\nIntroduce la cantidad de restricciones del problema: ");
	scanf("%d", &Restricciones);
	
	for(i=1;i<=Restricciones;i++){
		
		system("cls");
		
		printf("\nIntroduce los coeficientes de las variables de la restriccion %d\n",i);
		
		for(j=1;j<=xn;j++){	
			
	    	printf("\nIntroducir el valor de x[%d] ", j);
	    	scanf("%d", &x[i][j]);
    	}
    	
    	printf("\nSelecciona el tipo de igualdad de la restriccion %d:  1.(<=) 2.(=) 3.(>=) :  ",i);
    	scanf("%d", &Igualdad);
    	
    	while(Igualdad != 1 && Igualdad != 2 && Igualdad != 3) { //Esta funcion solamente evalua que no se pongan numeros distintos a 1 o 2
    		system("cls");
            printf("\nSelecciona solamente 1,2 o 3 para el tipo de igualdad de la restriccion %d 1.(<=) 2.(=) 3.(>=) : \n\n", i);
            scanf("%d", &Igualdad);
        }
        
        switch(Igualdad){  // PENDIENTE definir las variables artificiales s1 s2 e1 e2 dependiendo de la igualdad
        	
        	case 1:
        		
        		break;
        		
        	case 2:
        		
        		break;
        		
            case 3:
            	
            	break;
		}
    	
    	printf("\n\nIntroduce el valor de la igualdad de la restriccion %d: ",i);
    	scanf("%f", &b[i]);
	}
	
	return;
}

void impmat(){
	
	for(i=1;i<=xn;i++){
		printf("|x[%d]|");
		
		if(i==xn){
			printf("| b |");
		}
	}
	
	printf("\n");
	
	for(i=1;i<=Restricciones;i++){
		
		printf("\n");
		for(j=1;j<=xn;j++){
		
			printf("  |%d| ", x[i][j]);
			
			if(j==xn){
			printf("| %.2f |",b[i]);
	    	}
		}
	}
	
	return;
}

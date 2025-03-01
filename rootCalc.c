//SICILY SCHROEDER
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <complex.h>

void print_complex_number (complex c)
{
  double a,b ;
  a = creal(c) ;
  b = cimag(c) ;
  if (b >= 0) {
   	 printf("%22.16lf + %22.16lf I ",a,fabs(b)) ;
  } else {
   	 printf("%22.16lf - %22.16lf I ",a,fabs(b)) ;
  }
}

//highest degree last item in array
// sythetic division deviding a root out of a polynomial
// newPoly[n] will be highest degree, newPoly[0] will be remainder
complex* synthDiv(complex poly[], complex root, int size){
    int k;
    complex* newPoly = (complex*)malloc((size+1) * sizeof(complex));
    for (k = size ; k >=0 ; k--){
   	 if (k == size){
   		 newPoly[k] = poly[k];
   	 }else{
   		 newPoly[k] = root * newPoly[k+1] + poly[k];
   	 }
    }
    return newPoly;
}

//to remove remainder when calculating nested synthDiv()
complex* removeFirstElement(complex arr[], int size, int *newSize) {
    if (size <= 1) {
        *newSize = 0;  // If there's only one element, new array is empty
        return NULL;
    }

    *newSize = size - 1;  // New array size
    complex *newArr = (complex*)malloc(*newSize * sizeof(complex)); // Allocate new array

    if (!newArr) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    for (int i = 1; i < size; i++) {
        newArr[i - 1] = arr[i];  // Shift elements into new array
    }

    return newArr;
}

//cauchy's bound + rng
complex guessGen(complex a[],int n){
  complex x;
  double highest = 0.0;  // Store highest magnitude
  int i;
  double rp, ip;
  // Compute range of root using Cauchy's bound
  for (i = 0; i < n; i++) {
      x = a[i] / a[n];
      if (cabs(x) > highest) {
          highest = cabs(x);
      }
  }
  //printf("%lf \n", highest);
  highest++; // Adjust upper bound
  // Generate random real and imaginary parts in the range [-highest, highest]
  //rp = -1 * highest + (rand() / (double)RAND_MAX) * (2 * highest);
  //ip = highest + (rand() / (double)RAND_MAX) * (2 * highest);

  //weighted
  rp = highest * pow(rand() / (double)RAND_MAX, 2) * (rand() % 2 ? 1 : -1);

  if ((1 + rand() % 10) > 5){
    ip = 0;
  }else{
    ip = 5 * pow(rand() / (double)RAND_MAX, 2) * (rand() % 2 ? 1 : -1);
  }

  return rp + ip * I; // Construct complex number
}

complex newtons(complex g, complex a[],int n){
  complex X, top, bottom;
  int i;
  int newSize;
  X = 0;
  for (i=1 ;i<400; i++){
    top = 0;
    bottom = 0;
    X = g;


    // f(x)
    complex* synthPoly = synthDiv(a , X, n);
    top = synthPoly[0];

    // f'(x)
    newSize = 0;
    synthPoly = removeFirstElement(synthPoly, n + 1, &newSize);
    complex* synthPoly2 = synthDiv(synthPoly , X, newSize);
    bottom = synthPoly2[0];

    free(synthPoly2);
    free(synthPoly);

    //Xn+1 = Xn - f(Xn)/f'(Xn)
    X = X - top/bottom;

    //printf("%2d :  %20.10lf + %20.10lfI  \n", i, creal(X),cimag(X));
    if(g == X){
      return X;
    }
    //update next guess with previous result
    g = X;
  }
  return 0;
}


int main(){

  int n,k ;
  double v ;

  //printf("COMPILED UPDATE \n");

  printf("\nEnter the degree of the polynomial : ") ;
  scanf("%d", &n) ;

  complex a[n+1];

  printf("\nEnter the coefficients with constant term last\n") ;
  for (k = n ; k >= 0 ; k--) {
   	 scanf("%lf",&v) ;
   	 a[k] = v + I*0 ;
  }

  printf("\nThe coefficients are : \n") ;
  for (k = n ; k >= 0 ; k--) {
   	 printf("%2d :",k) ;
   	 print_complex_number(a[k]) ;
   	 printf("\n") ;
  }
  printf("\n") ;


  double rp,ip ;
  complex g;
  complex root;
  int found;
  int i, newSize;
  i = 0;
  complex rt[n];
  rp = 0;
  ip = 0;
  g = rp + ip * I ;
  found = 0;
  printf("\n\n") ;

  printf("first guess: ") ;
  print_complex_number(guessGen(a , n));
  printf("\n\n") ;


  while((i < 20000) && n != 0){
    i++;


    //no idea what the most efficient guess method is
    if(found){
      g = rt[n];
      //printf("guess: ");
      //print_complex_number(g);
      found = 0;
    }else if(i < 15000){
      if (i/2){
        rp = rp + .2;
        ip = 0;
      }else{
        ip = ip + 5;
      }
      if(i/3){
        rp = rp * -1;
      }
      g = rp + ip * I ;
    }else{
      printf("HERE")
      //cauchy's bound + rng
      //I dont actually thing this works
      g = guessGen(a , n);
      print_complex_number(g);
    }

    /*
    if(i == 15000){
      printf("switching guess method \n");
      i++;
    }*/

    //printf("%2d \n", i);


    root = newtons(g, a, n);

    if(root){
      found++;
      rp = 0;
      ip = 0;
      printf("root: ");
      print_complex_number(root);
      printf("\n");
      newSize = n - 1;
      complex* result = synthDiv(a, root, n);
      result = removeFirstElement(result, n + 1, &newSize);
      memcpy(a, result, (newSize) * sizeof(double complex));
      free(result);
      //printf("%2d", n-1 );
      rt[n-1] = root;
      n--;
    }
  }
  printf("uses of newtons : %2d \n", i);
 }

//test polynomial deflation
//need to write polynomial long division func
// make newtons a function
// after you find one root, factor that root out of the equation and solve the new smaller eq to find roots with multiplicity

// multiplicity could cause infinite run
// Continue so that the program uses Newton's method to find a root (possibly complex) of the polynomial

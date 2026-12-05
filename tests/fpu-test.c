#include <math.h>
#include <stdio.h>
volatile double x=2.0,y=3.0,z=0.5;
int main(void){
 double a=x*y+z,b=sqrt(x),c=sin(z),d=log(x),e=exp(z),g=pow(x,y),k=atan2(y,x);
 printf("arithmetic %.12f sqrt %.12f sin %.12f log %.12f exp %.12f pow %.12f atan2 %.12f\n",a,b,c,d,e,g,k);
 int ok=fabs(a-6.5)<1e-9&&fabs(b-1.414213562373095)<1e-9&&fabs(c-0.479425538604203)<1e-9&&fabs(d-0.693147180559945)<1e-9&&fabs(e-1.648721270700128)<1e-9&&fabs(g-8)<1e-9&&fabs(k-0.982793723247329)<1e-9;
 puts(ok?"FPU/LIBM PASS":"FPU/LIBM FAIL");return ok?0:20;
}

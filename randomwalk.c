#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<string.h>

int main(int argc, char*argv[]){

  int tmax, ntra, i, j, t, x, numtimes, nextTime, hindex;
  FILE**h;
  char filename[20];
  FILE*file1;
  FILE*file2;
  unsigned int seed;
  long int*x1; 
  long int*x2;
  long int*x4;
  double myrand, m1, m2,m4, d1, d2;

  if(argc!=3){
    fprintf(stderr,"\n\nI dati sulla linea di comando sono: %s, tmax, ntra\n\n", argv[0]);
    exit(EXIT_FAILURE);
  }
  tmax=atoi(argv[1]);
  ntra=atoi(argv[2]);

  x1=(long int*)calloc(tmax,sizeof(long int));
  x2=(long int*)calloc(tmax,sizeof(long int));
  x4=(long int*)calloc(tmax,sizeof(long int));
  if(x1==NULL || x2==NULL || x4==NULL){
    fprintf(stderr,"\nErrore nella prenotazione dinamica di memoria.\n"); 
    exit(EXIT_FAILURE);  }

  file1=fopen("/dev/random","r");
  if(file1==NULL){
    fprintf(stderr,"\nErrore nell'apertura di /dev/random.\n"); 
    exit(EXIT_FAILURE);  }

  fread(&seed,sizeof(unsigned int),1,file1); 
  srand(seed);
  fclose(file1);

  file2=fopen("dati.dat","w");
  if(file2==NULL){
    fprintf(stderr,"\nErrore nell'apertura del file 2.\n");
    exit(EXIT_FAILURE);
  }

  t=1;
  numtimes=0;

  while(t<=tmax){ 
    numtimes++;
    t*=10;
  }
  h=(FILE**)calloc(numtimes,sizeof(FILE*));
  if(h==NULL){
    fprintf(stderr,"\nErrore nella prenotazione dinamica di memoria.\n");
    exit(EXIT_FAILURE);  }

  for(i=0;i<numtimes;i++){
    if(i==0){
      t=1;
    }else{
      t*=10;
    }
    sprintf(filename, "datiT%d.dat", t);
    h[i]=fopen(filename,"w");
    if(h[i]==NULL){
      fprintf(stderr,"\nErrore nell'apertura del file.\n");
      exit(EXIT_FAILURE);
    }
  }
 
  for(i=0;i<ntra;i++){
    nextTime=1;
    hindex=0;
    x=0;
    for(j=1;j<=tmax;j++){
      myrand=(double)rand()/RAND_MAX;
      if(myrand<0.5){
	x++;
      }else{
	x--;
      }
      if(j==nextTime){
	fprintf(h[hindex],"%d\n", x);
	hindex++;
	nextTime*=10;
      }
      x1[j]+=x;
      x2[j]+=x*x;
      x4[j]+=x*x*x*x;
    }
  }
  
  fprintf(file2,"#TEMPO\tX\tERR(X)\tX2\tERR(X2)\n\n");

  for(i=0;i<tmax;i++){
    m1=(double)x1[i]/ntra;
    m2=(double)x2[i]/ntra;
    m4=(double)x4[i]/ntra;
    d1=sqrt((m2-m1*m1)/ntra);
    d2=sqrt((m4-m2*m2)/ntra);
    fprintf(file2,"\n%d\t%.2lf\t%.2lf\t%.2lf\t%.2lf", i+1, m1, d1, m2, d2);
  }
  
  fclose(file2);

  for(i=0;i<numtimes;i++){
    fclose(h[i]);
  }

  free(x1);
  free(x2);
  free(x4);
  free(h);
  
  return 0;
}

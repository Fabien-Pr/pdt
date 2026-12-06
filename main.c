#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "func.h"

int main(int argc, char**argv){
	int series=12;//default series when it's not filled in
	uint8_t ratio_below=0,ratio_above=0;
	int c,i,Ra_index,Rb_index,flagnumber=0;
	int in_out[2]={1,1};
	float ratio,ratio_buffer;
	int* tab;
	int* secondary_tab;
	int result_size=DEPTH;
   	resistor r={1000,1000};
    	result* result_list;
          
    	while((c=getopt(argc,argv,"s:n:"))!=-1){ //parse for the -s option
        	switch(c){
           	case 's':
                	series=atoi(optarg);
			flagnumber++;
                break;
		case 'n':
			result_size=atoi(optarg);
			flagnumber++;
			if(result_size<1 || result_size>10){
				printf("Invalid number of output results\n  ");
				return(1);
			}
           	case '?':
              	  break;
        	}
    	}

 		if(argc!=(flagnumber*2+3)){
			printf("invalid number of arguments\n");
			return(1);}
		result_list=malloc(sizeof(result)*result_size);
		if(result_list==NULL){
			printf("Error allocating memory\n");
			return(1);	
		}
	
    	for(;optind<argc;optind++){
        	in_out[argc-(optind+1)]=atoi(argv[optind]);
    	}
    	//ratio is the smaller one over bigger one
    	ratio = (in_out[0]>in_out[1])? ((float)in_out[1]/(float)in_out[0]) :((float)in_out[0]/(float)in_out[1]) ; //put in function as inline ?

    	tab =resistor_Series(series);// get the resistor tab corresponding to the series returns 0 on invalid series number maybe check that on argument parse ?
    	if(tab==0){
        	printf("invalid resistor series\n");
        	return(1);
    	}
    	for(i=0;i<result_size;i++){//initialization of the result list
        	result_list[i].ratio=1;
        	result_list[i].r=r;
        	result_list[i].error=(1-ratio)/ratio;
   	 }

    	for(Ra_index=0;Ra_index<series;Ra_index++){
        	r.Ra=tab[Ra_index];
   	for(Rb_index=0;Rb_index<series;Rb_index++){
        	r.Rb=tab[Rb_index];
        	ratio_buffer=compute_ratio(r);
		if(ratio_buffer>ratio && ratio_above==0){
			ratio_above=1;
		}
		if(ratio_buffer<ratio && ratio_below==0){
			ratio_below=1;
		}
        	compare_ratio(ratio,ratio_buffer,result_size,r,result_list);
    	}   
   	}
	if(ratio_below==0){
		secondary_tab= multiply_resistor_series(tab, series,10);
    	for(Ra_index=0;Ra_index<series;Ra_index++){
        	r.Ra=secondary_tab[Ra_index];
   	for(Rb_index=0;Rb_index<series;Rb_index++){
        	r.Rb=tab[Rb_index];
        	ratio_buffer=compute_ratio(r);
		if(ratio_buffer>ratio && ratio_above==0){
			ratio_above=1;
		}
		if(ratio_buffer<ratio && ratio_below==0){
			ratio_below=1;
		}
        	compare_ratio(ratio,ratio_buffer,result_size,r,result_list);
    	}   
   	}
	}
	//add a check for having ratioes around the chosen ratio and compute with the higer series
 	for(i=0;i<result_size;i++){
    	printf("%f %d %d %f\n",result_list[i].ratio,result_list[i].r.Ra,result_list[i].r.Rb,result_list[i].error);
	}

	free(result_list);
	return(0);
}

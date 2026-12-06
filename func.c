#include "func.h" 
int valueTable192[192]={ //resistor values are initialized because they arent predictable
100,101,102,104,105,106,107,109,110,111,113,114,115,117,118,120,
121,123,124,126,127,129,130,132,133,135,137,138,140,142,143,145,
147,149,150,152,154,156,158,160,162,164,165,167,169,172,174,176,
178,180,182,184,187,189,191,193,196,198,200,203,205,208,210,213,
215,218,221,223,226,229,232,234,237,240,243,246,249,252,255,258,
261,264,267,271,274,277,280,284,287,291,294,298,301,305,309,312,
316,320,324,328,332,336,340,344,348,352,357,361,365,370,374,379,
383,388,392,397,402,407,412,417,422,427,432,437,442,448,453,459,
464,470,475,481,487,493,499,505,511,517,523,530,536,542,549,556,
562,569,576,583,590,597,604,612,619,626,634,642,649,657,665,673,
681,690,698,706,715,723,732,741,750,759,768,777,787,796,806,816,
825,835,845,856,866,876,887,898,909,920,931,942,953,965,976,988};
int seriesUsed[192];
int valueTable48[48]={ 100,110,120,130,150,160,180,200,220,240,
270,300,330,360,390,430,470,510,560,620,680,750,820,910
};

int* resistor_Series(const int series){
    int i;
    int * valuesPtr=0;
    if((series==3) |(series==6) |(series==12) |(series==24)){
        valuesPtr=seriesUsed;
        for(i=0;i<series;i++){
            valuesPtr[i]=valueTable48[48*i/(2*series)];
        }
    }
    if(series==48){
        valuesPtr=valueTable48;
    }
    if(series==96 ){
        valuesPtr=seriesUsed;
        for(i=0;i<series;i++){
            valuesPtr[i]=valueTable192[2*i];
        }
    }
    if(series==192){
        valuesPtr=valueTable192;
    }
    
    return(valuesPtr);
}

float compute_ratio(resistor r){
    return((float)r.Rb/((float)r.Ra+r.Rb));
}

int compare_ratio(float ratio, float new_ratio,int depth,resistor r,result* result_list){
    if(fabs(ratio-result_list[depth-1].ratio)<=fabs(ratio-new_ratio)){
        return(0);
    }
    int i,pos_sorted;
    for(i=depth-1;i>=0;i--){
        //printf("%f %f ",fabs(ratio-ratio_best[i]),fabs(ratio-new_ratio));
        if(fabs(ratio-result_list[i].ratio)<=fabs(ratio-new_ratio)){
            
            break;
        }
    }
    pos_sorted=i;
    for(i=depth-1;i>=pos_sorted+1;i--){
        result_list[i].ratio=result_list[i-1].ratio;
        result_list[i].r=result_list[i-1].r;
        result_list[i].error=result_list[i-1].error;

    }
    result_list[pos_sorted+1].ratio=new_ratio;
    result_list[pos_sorted+1].r=r;
    result_list[pos_sorted+1].error=(new_ratio-ratio)/ratio;
    
    return(0);
}

int* multiply_resistor_series(int* resistor_series,int series,int multiplier){
	if(resistor_series==NULL){
		printf("error, provided resistor tab is empty");
		return(NULL);
	}
	int* new_series = malloc(sizeof(int)*series);
	if(new_series==NULL){
		return(NULL);
	}
	for(int i=0;i<series;i++){
		new_series[i]=resistor_series[i]*multiplier;
	}
	return new_series;
}

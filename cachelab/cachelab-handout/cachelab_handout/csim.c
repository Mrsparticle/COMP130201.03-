#include "cachelab.h"
#include <stdlib.h>
#include<string.h>
#include<stdio.h>

/*
 姓名: 吴宸熙
 学号: 23307130446
 */

int count_h = 0;
int count_m = 0;
int count_e = 0;
long long clock = 0;

typedef struct cache_line{
    int valid;
    int tag;
    int block;
    int time;
}Cache_line;

typedef struct cache_set{
    int line_num;
    struct cache_line* lines;
}Cache_set;

typedef struct cache{
    int set_num;
    struct cache_set* sets;
}Cache;


int hit(Cache_set _cache_set ,int tar_tag){
    int val, t, i;
    for(i = 0;i != _cache_set.line_num; ++i){
        val = (_cache_set.lines)[i].valid;
        t = (_cache_set.lines)[i].tag;
        if(val && (t == tar_tag)){
            (_cache_set.lines)[i].time = clock;
            return 1;
        }
    }
    return 0;
}

int fill(Cache_set* _cache_set,int tar_tag){
    struct cache_line line;
    int i;
    for(i = 0;i != _cache_set->line_num; ++i){
        line = (_cache_set->lines)[i];
        
        if(line.valid == 0){
            (_cache_set->lines)[i].tag = tar_tag;
            (_cache_set->lines)[i].valid = 1;
            (_cache_set->lines)[i].time = clock;
            return 1;
        }
            
    }
    return 0;
}

void eviction_and_fill(Cache_set* _cache_set,int tar_tag){
    int min_clk = (_cache_set->lines)[0].time;
    int rep_pos = 0;
    int i;
    Cache_line line;
    for(i = 0;i != _cache_set->line_num; ++i){
        line = (_cache_set->lines)[i];
        if(line.time < min_clk){
            rep_pos = i;
            min_clk = line.time;
        }
         
    }
    (_cache_set->lines)[rep_pos].tag = tar_tag;
    (_cache_set->lines)[rep_pos].time = clock;
    return ;
}

void updateCache(Cache *_cache, int set_idx,int tag,int v){
    if(hit((_cache->sets)[set_idx], tag)){
        ++count_h;
        if(v)
            printf("hit ");
    }
    else{
        ++count_m;
        if(v)
            printf("miss ");

        if(!fill(&((_cache->sets)[set_idx]), tag)){
            ++count_e;
            if(v)
                printf("eviction ");

            eviction_and_fill(&((_cache->sets)[set_idx]), tag);
        }
    }
}

void init(Cache *_cache,int s,int e){
    int S = 1 << s;
    int i, j;

    _cache->set_num = S;
    _cache->sets = (Cache_set*)malloc(S*sizeof(Cache_set));
    for(i = 0; i < S; ++i){
        _cache->sets[i].line_num = e;
        _cache->sets[i].lines = (Cache_line*)malloc(e*sizeof(Cache_line));
        for(j = 0; j < e; ++j){
            _cache->sets[i].lines[j].valid = 0;
            _cache->sets[i].lines[j].tag = 0;
            _cache->sets[i].lines[j].time = 0;
        }
    }
}


int main(int argc, char* argv[])
{
    int v, s, e, b; 
    char command;
    char file_format[20] = " %c %llx,%d";

    long long addr;
    int size;
    int set_idx, tag, set_mask;

    Cache _cache;

    char filename[20];
    FILE *tracefile = NULL;

    if(strcmp(argv[1], "-v") == 0){
        s = atoi(argv[3]);
        e = atoi(argv[5]);
        b = atoi(argv[7]);
        v = 1;
        strcat(filename,argv[9]);  
    }
    else{
        s = atoi(argv[2]);
        e = atoi(argv[4]);
        b = atoi(argv[6]);
        v = 0;   
        strcat(filename,argv[8]);         
    }
    tracefile = fopen(filename, "r");
    if(tracefile == NULL){
        printf("can't open file %s", filename);
        return 1;
    }

    init(&_cache, s,e);
    while(fscanf(tracefile, file_format , &command, &addr, &size)>0){
		if(command=='I') continue;

        set_mask = (1 << s) - 1;
		set_idx = (addr>>b) & set_mask;
        addr = (unsigned)addr;
        tag = addr >> (s + b);

		if(command=='L' || command=='S'){
            ++clock;
            if(v)
                printf("%c %llx,%d ", command, addr, size);
            updateCache(&_cache, set_idx, tag, v);
        }
	    	

		if(command=='M'){
            ++clock;
            if(v){
                printf("%c %llx,%d ", command, addr, size);
            }
                
	        updateCache(&_cache, set_idx, tag, v);
	    	updateCache(&_cache, set_idx, tag, v);

		}
		if(v) 
            printf("\n");	
    }

    fclose(tracefile);


    printSummary(count_h, count_m, count_e);  
    return 0;
}

#include <string.h>


int rmchar(char *s, int index){
	
	const int S_LEN = strlen(s);
	
	if (S_LEN < 1 || index < 0  || index >= S_LEN)
		return 1;
	
	for (int i = index; i < S_LEN; i++){
		s[i] = s[i + 1];
	}
	
	return 0;
}

int rmrange(char *s, int index, int range){
	
	const int S_LEN = strlen(s);
	
	
	if (S_LEN < 1 || index < 0 || index > S_LEN || range < 0 || index + range >= S_LEN)
		return 1;
	
	if (range == 0)
		return (rmchar(s, index));
	
	for (int i = index; i < S_LEN - range; i++){
		s[i] = s[i + range];
	}
	
	s [S_LEN - range] = '\0';
	
	return 0;
}

int addchar(char *s, int index, char replace){
	
	const int S_LEN = strlen(s);
	
	if (index < 0 || index > S_LEN)
		return 1;
	
	for (int i = S_LEN; i > index; i--){
		s[i] = s[i - 1];
	}
	s[S_LEN + 1] = '\0';
	s[index] = replace;
	return 0;
}

int addrange(char *s, int index, const char *adds){
	
	const int S_LEN = strlen(s);
	const int A_LEN = strlen(adds);
	
	if (index < 0 || index > S_LEN)
		return 1;
	
	for (int i = S_LEN; i >= index; i--){
		s[i + A_LEN] = s[i];
	}
	
	for (int i = index; i - index < A_LEN; i++){
		s[i] = adds[i - index];
	}
	
	return 0;
}

int findAndReplace(char *s, const char *p, const char replace){
	
	const int P_LEN = strlen(p);
	int sLen = strlen(s);
	
	if (sLen < 1 || P_LEN < 1)
		return 1;
	if (replace == '\0'){
		//find
		for (int i = 0; i < sLen; i++){
			for (int j = 0; j < P_LEN; j++){
				if (s[i] == p[j]){
					rmchar(s, i);
					i--;
					sLen--;
					break;
				}
			}
			
		}
	}
	
	else{
		//find
		for (int i = 0; i < sLen; i++){
			for (int j = 0; j < P_LEN; j++){
				if (s[i] == p[j]){
					s[i] = replace;
					break;
				}
			}
			
		}		
	}
	
	return 0;
}





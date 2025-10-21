#include <iostream>
#include <fstream>
#include <thread>
#include <random>

using std::cout, std::endl, std::this_thread::sleep_for;
using namespace std::chrono_literals;
std::ofstream logfile;
									            //		      YOU CAN SET THESE CONSTS WHILE DEBUGING
const int TIME_TO_SLEEP = 20;					//  <======== Animation delay (ms)
const bool PRINT_STEPS = true;					//  <======== Enable / disable animation
const int STEPS_LIMIT =  256;					//  <======== Steps limit for each run
const int N_TESTS = 10;						    //  <======== Number of each test runs (>=100 for statistics)

//	=========================================  YOUR CODE HERE  ==========================================
//	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|
//	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v

// ========================================= YOUR CODE HERE =========================================

char moves_min[STEPS_LIMIT + 1];
int counter_min;
bool flagORDER;
int move_index;
bool delivery_complete;

void Reset()
{
    flagORDER = false;
    counter_min = STEPS_LIMIT + 1;
    move_index = 0;
    delivery_complete = false;
    for(int i = 0; i < STEPS_LIMIT + 1; i++) {
        moves_min[i] = 'x';
    }
}

void FindOrder(char map[][8], int ant_x, int ant_y, int home_x, int home_y, int sample_x, int sample_y)
{
    char lab[8][8];
    int local_counter_min = STEPS_LIMIT + 1;
    char local_moves_min[STEPS_LIMIT + 1];
    bool local_flagORDER = false;
    
    for(int k = 0; k < 1000000; k++){
        for(int i = 0; i < 8; i++){
            for(int j = 0; j < 8; j++){
                lab[i][j] = map[i][j];
            }
        }
        
        int ax = ant_x;
        int ay = ant_y;
        char moves[STEPS_LIMIT + 1];
        int counter = 0;
        bool success = false;
        
        while(counter < STEPS_LIMIT && !success){
            int num = rand() % 4;
            int tox = ax, toy = ay, totox = ax, totoy = ay, pullx = ax, pully = ay;
            bool toB = true, totoB = true, pullB = true;
            char move_dir;
            
            if(num == 0){tox--; totox -= 2; pullx++; toB = (tox >= 0); totoB = (totox >= 0); pullB = (pullx < 8); move_dir = 'u';}
            if(num == 1){tox++; totox += 2; pullx--; toB = (tox < 8); totoB = (totox < 8); pullB = (pullx >= 0); move_dir = 'd';}
            if(num == 2){toy--; totoy -= 2; pully++; toB = (toy >= 0); totoB = (totoy >= 0); pullB = (pully < 8); move_dir = 'l';}
            if(num == 3){toy++; totoy += 2; pully--; toB = (toy < 8); totoB = (totoy < 8); pullB = (pully >= 0); move_dir = 'r';}
            
            moves[counter] = move_dir;
            counter++;

            if (!toB) continue;
            
            if (lab[tox][toy] == '.' || lab[tox][toy] == 'O')
            {
                char prev_ant = lab[ax][ay];
                lab[tox][toy] = (lab[tox][toy] == '.') ? 'a' : '@';
                
                if (!pullB || lab[pullx][pully] == '.' || lab[pullx][pully] == 'O') { 
                    lab[ax][ay] = (prev_ant == 'a') ? '.' : 'O'; 
                    ax = tox; ay = toy;
                    continue;
                }
                
                if (lab[pullx][pully] == '%' && prev_ant == '@') {
                    success = true;
                    if(counter < local_counter_min){
                        local_counter_min = counter;
                        for(int i = 0; i < counter; i++){
                            local_moves_min[i] = moves[i];
                        }
                        local_flagORDER = true;
                    }
                    break;
                }
                
                if (lab[pullx][pully] == '#' && prev_ant == '@') { 
                    break; 
                }
                
                lab[ax][ay] = lab[pullx][pully]; 
                lab[pullx][pully] = '.'; 
                ax = tox; ay = toy;
                continue;
            }
            
            if (lab[tox][toy] == '%')
            {
                if (!totoB || lab[totox][totoy] == '#') break;
                
                if (lab[totox][totoy] == 'O') {
                    success = true;
                    if(counter < local_counter_min){
                        local_counter_min = counter;
                        for(int i = 0; i < counter; i++){
                            local_moves_min[i] = moves[i];
                        }
                        local_flagORDER = true;
                    }
                    break;
                }
                
                if (lab[totox][totoy] == '.') { 
                    char prev_ant = lab[ax][ay];
                    lab[tox][toy] = 'a'; 
                    lab[ax][ay] = (prev_ant == 'a') ? '.' : 'O'; 
                    lab[totox][totoy] = '%'; 
                    ax = tox; ay = toy;
                    continue; 
                }
                break;
            }
            
            if (lab[tox][toy] == '#')
            {
                if (!totoB || lab[totox][totoy] != '.') break;
                char prev_ant = lab[ax][ay];
                lab[tox][toy] = 'a'; 
                lab[ax][ay] = (prev_ant == 'a') ? '.' : 'O';
                lab[totox][totoy] = '#'; 
                ax = tox; ay = toy;
                continue;
            }
        }
    }
    
    if (local_flagORDER) {
        counter_min = local_counter_min;
        for(int i = 0; i < local_counter_min; i++) {
            moves_min[i] = local_moves_min[i];
        }
        flagORDER = true;
    }
}

char Move(char map[][8], int ant_x, int ant_y, int home_x, int home_y, int sample_x, int sample_y)
{
    if (delivery_complete) {
        return 'x';
    }
    
    if (!flagORDER) {
        FindOrder(map, ant_x, ant_y, home_x, home_y, sample_x, sample_y);
    }
    
    if (flagORDER && move_index < counter_min) {
        char next_move = moves_min[move_index];
        move_index++;
        
        if (move_index >= counter_min) {
            delivery_complete = true;
        }
        
        return next_move;
    }
    
    return 'x';
}

// ========================================= YOUR CODE HERE =========================================
	//==============================================================================================================================================


	/*if(flagU){flagU = false; return 'u';}
	if(flagD){flagD = false; return 'd';}
	if(flagR){flagR = false; return 'r';}
	if(flagL){flagL = false; return 'l';}
	if(flag2U){flag2U = false; return 'u';}
	if(flag2D){flag2D = false; return 'd';}
	if(flag2R){flag2R = false; return 'r';}
	if(flag2L){flag2L = false; return 'l';}
	if(flag3U){flag3U = false; return 'u';}
	if(flag3D){flag3D = false; return 'd';}
	if(flag3R){flag3R = false; return 'r';}
	if(flag3L){flag3L = false; return 'l';}
	if(flag4U){flag4U = false; return 'u';}
	if(flag4D){flag3D = false; return 'd';}
	if(flag4R){flag4R = false; return 'r';}
	if(flag4L){flag4L = false; return 'l';}

    if(home_x == 0 || home_x == 7){
		flagAngleHome = true;
	}
	if(flagAngleHome){
		if(sample_x != home_x && sample_y != home_y && ant_x != sample_x){
            if(sample_x - ant_x > 1){
				return 'd';
			}
			if(sample_x - ant_x < -1){
				return 'u';
			}
			if((sample_x - ant_x) * (sample_x - ant_x) == 1 && sample_y != ant_y){
				if(sample_y > ant_y){
					return 'r';
				}else{
					return 'l';
				}
			}
		}
	}

	if(home_x == 0 && ant_x == 0 && sample_x == 1 && sample_y == ant_y && ant_y == home_y){
        flag4U = true;
		flag3R = true;
		flag2D = true;
		flagD = true;
		return 'l';
	}
	if(home_x == 7 && ant_x == 7 && sample_x == 6 && sample_y == ant_y && ant_y == home_y){
        flag4D = true;
		flag3L = true;
		flag2U = true;
		flagU = true;
		return 'r';
	}
	if(home_y == 0 && ant_y == 0 && sample_y == 1 && sample_x == ant_x && ant_x == home_x){
        flag4L = true;
		flag3U = true;
		flag2R = true;
		flagR = true;
		return 'd';
	}
	if(home_y == 7 && ant_y == 7 && sample_y == 6 && sample_x == ant_x && ant_x == home_x){
        flag4R = true;
		flag3D = true;
		flag2L = true;
		flagL = true;
		return 'u'; 
	}
	if(sample_x != home_x && sample_y != home_y && ant_x != sample_x){
		if(sample_x > ant_x){
			return 'd';
		}else{
			return 'u';
		}
	}
	if(sample_x != home_x && sample_y != home_y && ant_x == sample_x){
		if(sample_y - ant_y > 1){
			return 'r';
		}
		if(sample_y - ant_y < -1){
			return 'l';
		}
		if(sample_y - ant_y == 1){
			return 'l';
		}
		if(sample_y - ant_y == -1){
			return 'r';
		}
	}
	if(sample_y == home_y && sample_y != ant_y){
        if(sample_y - ant_y == 1 && sample_x > home_x){
			flagR = true;
			return 'u';
		}
		if(sample_y - ant_y == 1 && sample_x < home_x){
			flagR = true;
			return 'd';
		}
		if(sample_y - ant_y == -1 && sample_x > home_x){
			flagL = true;
			return 'u';
		}
		if(sample_y - ant_y == -1 && sample_x < home_x){
			flagL = true;
			return 'd';
		}
	}
	if(sample_y == home_y && sample_y == ant_y){
		if(sample_x - ant_x > 1){
			return 'd';
		}
		if(sample_x - ant_x < -1){
			return 'u';
		}
		if(sample_x < home_x){
			return 'd';
		}else{
			return 'u';
		}
	}
	if(sample_x == home_x && sample_x == ant_x){
		if(sample_y - ant_y > 1){
			return 'r';
		}
		if(sample_y - ant_y < -1){
			return 'l';
		}
		if(sample_y < home_y){
			return 'r';
		}else{
			return 'l';
		}
	}
	
	return 'x';*/

//	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^	^
//	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|
//	=========================================  YOUR CODE HERE  ==========================================



//	========================================= ! DO NOT TOUCH ! ==========================================
//	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|	|
//	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v	v

void ClearLab(char lab[][8])
{
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
			lab[i][j] = '.';
}
void PrintLab(char lab[][8])
{
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++)
			printf("%c ", lab[i][j]); // cout << lab[i][j] << ' ';
		printf("\n");// cout << endl;
	}
}
bool MakeLab(char lab[][8], int ax, int ay, int Ox, int Oy, int gx, int gy, int rn, int rx[], int ry[])
{
	ClearLab(lab);
	if ((gx == ax && gy == ay) || (gx == Ox && gy == Oy)) { return false; }

	for (int i=0;i<rn;i++)
		lab[rx[i]][ry[i]] = '#';
	if (ax == Ox && ay == Oy)
		lab[ax][ay] = '@';
	else
	{
		lab[ax][ay] = 'a';
		lab[Ox][Oy] = 'O';
	}
	lab[gx][gy] = '%';
	return true;
}
void CopyLab(char lab[][8], char copy[][8], int* ax, int* ay, int* Ox, int* Oy, int* gx, int* gy)
{
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++)
		{
			copy[i][j] = lab[i][j];
			switch (copy[i][j])
			{
			case 'a': *ax = i; *ay = j; break;
			case '%': *gx = i; *gy = j;	break;
			case 'O': *Ox = i; *Oy = j;	break;
			case '@': *ax = i; *ay = j; *Ox = i; *Oy = j; break;
			default: break;
			}
		}
}

bool MakeLab(char lab[][8], int ax, int ay, int Ox, int Oy, int gx, int gy, int rn)
{
	int rx[64] = { 0 };
	int ry[64] = { 0 };

	if (!MakeLab(lab, ax, ay, Ox, Oy, gx, gy, 0, rx, ry))
    {
        logfile<<"GEN-ERR";
        return false;
    }


	int count = rn;
	int stop = 16;
	while (count > 0) {
		for (int i = 0; i < 8; i++)
			for (int j = 0; j < 8; j++)
			{
				if (lab[i][j] == '.' && rand() % 64 < rn && (abs(i - Ox) + abs(j - Oy) > 2))
				{
					lab[i][j] = '#'; count--;
					if (count == 0) return true;
				}
			}
		stop--;
		if (stop == 0)return false;
	}
	return true;
}

int GoTest(char lab[][8], bool doprint)
{
    logfile<<"#\tNew test... ";
	Reset();
	for (int s = 1; s < STEPS_LIMIT+1; s++)
	{
		if (doprint)
		{
			sleep_for(std::chrono::milliseconds(TIME_TO_SLEEP));
			//system("CLS");
			printf("Step: %d / %d                       \n",s, STEPS_LIMIT);
			PrintLab(lab);
			for (int l = 0; l < 9; l++)
			{
				printf("\r\033[A");
			}
		}
		char copy[8][8];
		int ax, ay, Ox, Oy, gx, gy;
		CopyLab(lab, copy, &ax, &ay, &Ox, &Oy, &gx, &gy);
		char c = Move(copy, ax, ay, Ox, Oy, gx, gy);
		if (c=='x') {logfile<<" terminated at step "<<s<<"!\n"; return -1;} //breaking this ant run
		if (c=='q') {logfile<<" terminated!\n"; return -2;} //breaking this ant run

		int tox = ax, toy = ay, totox = ax, totoy = ay, pullx = ax, pully = ay;
		bool toB = true, totoB = true, pullB = true;
		switch (c)
		{
		case 'u': tox--; totox -= 2; pullx++; toB = (tox >= 0); totoB = (totox >= 0); pullB = (pullx < 8); break;
		case 'd': tox++; totox += 2; pullx--; toB = (tox < 8); totoB = (totox < 8); pullB = (pullx >= 0); break;
		case 'l': toy--; totoy -= 2; pully++; toB = (toy >= 0); totoB = (totoy >= 0); pullB = (pully < 8); break;
		case 'r': toy++; totoy += 2; pully--; toB = (toy < 8); totoB = (totoy < 8); pullB = (pully >= 0); break;
		default: //FAIL
			break;
		}
		if (!toB) continue; //wall
		if (lab[tox][toy] == '.' || lab[tox][toy] == 'O') //simple move or pull
		{
			lab[tox][toy] = (lab[tox][toy] == '.') ? 'a' : '@';
			if (!pullB || lab[pullx][pully] == '.' || lab[pullx][pully] == 'O') { lab[ax][ay] = (lab[ax][ay] == 'a') ? '.' : 'O'; continue; }//simple move
			if (lab[pullx][pully] == '%' && lab[ax][ay] == '@') { logfile<<" done in "<<s<<" steps!\n"; return s; }//DONE with pull
			if (lab[pullx][pully] == '#' && lab[ax][ay] == '@') { lab[ax][ay] = 'O';  continue; } //cant pull # to O
			lab[ax][ay] = lab[pullx][pully]; lab[pullx][pully] = '.'; continue;//pull # or %

		}
		if (lab[tox][toy] == '%')
		{
			if (!totoB || lab[totox][totoy] == '#') continue; //wall or blocked
			if (lab[totox][totoy] == '.') { lab[tox][toy] = 'a'; lab[ax][ay] = (lab[ax][ay] == 'a') ? '.' : 'O'; lab[totox][totoy] = '%'; continue; } //push % to .
			if (lab[totox][totoy] == 'O') { logfile<<" done in "<<s<<" steps!\n"; return s; } //DONE with push
		}
		if (lab[tox][toy] == '#')
		{
			if (!totoB || lab[totox][totoy] != '.') continue; //wall or blocked
			lab[tox][toy] = 'a'; lab[ax][ay] = (lab[ax][ay] == 'a') ? '.' : 'O';; lab[totox][totoy] = '#'; continue;  //push # to .
		}
	}
	logfile<<" fail!\n";
	return -1;
}

void StopAll()
{
    cout << "Terminated!" << endl;
	logfile << "#####\tTerminated!\n";
    logfile.close();
    exit(0);
}

int main()
{
    printf("Starting new Antonina runs!\nSTEPS_LIMIT=%d N_TESTS=%d\n",STEPS_LIMIT,N_TESTS);
    logfile.open ("antlog.txt");
    logfile << "#####\tStarting new Antonina runs!\n#####\tSTEPS_LIMIT="<<STEPS_LIMIT<<"\tN_TESTS="<<N_TESTS<<"\n";
	srand(time(NULL));
	char lab[8][8];
	int rx[64];
	int ry[64];
	int nr = 0;
	int wins;
	int sum;
	int score,wr,as;
	int totalscore = 0;

	//Test 00 	one line not at walls
	logfile << "#####\tStarting Test 00...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax = 1 + rand() % 6, ay = 1 + rand() % 6;
		int gx = ax, gy = ay;
		if (rand() % 2 == 0) while (gx == ax) gx = 1 + rand() % 6;
		else while (gy == ay) gy = 1 + rand() % 6;
		MakeLab(lab, ax, ay, ax, ay, gx, gy, 0);
		//test
		printf("Test 00: %d/%d             \n",i,N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100*(wins * STEPS_LIMIT - sum)/ STEPS_LIMIT/ N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 00: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 00: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 01 	no line not at walls
	logfile << "#####\tStarting Test 01...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax = 1 + rand() % 6, ay = 1 + rand() % 6;
		int gx = ax, gy = ay;
		while (gx == ax) gx = 1 + rand() % 6;
		while (gy == ay) gy = 1 + rand() % 6;
		MakeLab(lab, ax, ay, ax, ay, gx, gy, 0);
		//test
		printf("Test 01: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 01: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 01: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 02 	one line O at wall
	logfile << "#####\tStarting Test 02...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax = 1 + rand() % 6, ay = 1 + rand() % 6;
		if (rand() % 2 == 0) ax = (rand() % 2 == 0) ? 0 : 7;
		else ay = (rand() % 2 == 0) ? 0 : 7;
		int gx = ax, gy = ay;
		if (rand() % 2 == 0) while (gx == ax) gx = rand() % 8;
		else while (gy == ay) gy = rand() % 8;
		MakeLab(lab, ax, ay, ax, ay, gx, gy, 0);
		//test
		printf("Test 02: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 02: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 02: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 03 	all in corners
	logfile << "#####\tStarting Test 03...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax = (rand() % 2 == 0)?0:7, ay = (rand() % 2 == 0) ? 0 : 7;
		int gx = ax, gy = ay;
		while (gx == ax && gy == ay)
		{
			gx = (rand() % 2 == 0) ? 0 : 7;
			gy = (rand() % 2 == 0) ? 0 : 7;
		}
		MakeLab(lab, ax, ay, ax, ay, gx, gy, 0);
		//test
		printf("Test 03: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 03: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 03: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 04 	at 1 line with 1 #
	logfile << "#####\tStarting Test 04...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax = rand() % 8, ay = rand() % 8;
		int gx = ax, gy = ay;
		if (rand() % 2 == 0) while (abs(gx - ax) < 2) gx = rand() % 8;
		else while (abs(gy - ay) < 2) gy = rand() % 8;
		rx[0] = (gx + ax) / 2;
		ry[0] = (gy + ay) / 2;
		MakeLab(lab, ax, ay, ax, ay, gx, gy, 1, rx, ry);
		//test
		printf("Test 04: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 04: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 04: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 05 	not at 1 line with 2 #
	logfile << "#####\tStarting Test 05...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax = rand() % 8, ay = rand() % 8;
		int gx = ax, gy = ay;
		while (gx == ax) gx = rand() % 8;
		while (gy == ay) gy = rand() % 8;
		rx[0] = gx;	ry[0] = ay;
		rx[1] = ax;	ry[1] = gy;
		MakeLab(lab, ax, ay, ax, ay, gx, gy, 2, rx, ry);
		//test
		printf("Test 05: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 05: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 05: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Tests 06-09 	not at 1 line with many #
	nr = 4;
	for (int k = 0; k < 4; k++)
	{
        logfile << "#####\tStarting Test 0"<<k+6<<"...\n";
		wins = 0;
		sum = 0;
		for (int i = 0; i < N_TESTS; i++)
		{
			int ax = rand() % 8, ay = rand() % 8;
			int gx = ax, gy = ay;
			while (gx == ax) gx = rand() % 8;
			while (gy == ay) gy = rand() % 8;
            bool done = false;
            while(!done)
			    done = MakeLab(lab, ax, ay, ax, ay, gx, gy, nr);
			//test
			printf("Test 0%d: %d/%d             \n", 6+k, i, N_TESTS);
			int res = GoTest(lab, PRINT_STEPS);
			if (res > 0) { wins++; sum += res; }
			else if(res==-2) StopAll();
			printf("\r\033[A");
		}
		score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
		totalscore += score;
		wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
        printf("Test 0%d: winrate=%d%% av.steps=%d score=%d\n",6+k, wr, as, score);
        logfile << "#####\tTest 0"<<k+6<<": winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";
		nr *= 2;
	}

	//Test 10 1 block line
	logfile << "#####\tStarting Test 10...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax, ay, gx, gy;
		nr = 8;
		if(rand() % 2 == 0) //vert
		{
			ax = rand() % 8; gx = rand() % 8;
			if (rand() % 2 == 0) {ay = rand() % 2; gy = 6+rand() % 2;}
			else {ay = 6 + rand() % 2; gy = rand() % 2;}
			int y = 2 + rand() % 4;
			for (int ir = 0; ir < 8; ir++) { rx[ir] = ir; ry[ir] = y; }
		}
		else
		{
			ay = rand() % 8; gy = rand() % 8;
			if (rand() % 2 == 0) {ax = rand() % 2; gx = 6 + rand() % 2;}
			else {ax = 6 + rand() % 2; gx = rand() % 2;}
			int x = 2 + rand() % 4;
			for (int ir = 0; ir < 8; ir++) { rx[ir] = x; ry[ir] = ir; }
		}
		MakeLab(lab, ax, ay, ax, ay, gx, gy, nr, rx, ry);
		//test
		printf("Test 10: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 10: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 10: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 11 2 block lines
	logfile << "#####\tStarting Test 11...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax, ay, gx, gy;
		nr = 16;
		if (rand() % 2 == 0) //vert
		{
			ax = rand() % 8; gx = rand() % 8;
			if (rand() % 2 == 0) { ay = rand() % 2; gy = 6 + rand() % 2; }
			else { ay = 6 + rand() % 2; gy = rand() % 2; }
			int y= 2 + rand() % 3;
			for (int ir = 0; ir < 8; ir++) { rx[ir * 2] = ir; ry[ir * 2] = y; rx[ir * 2 + 1] = ir; ry[ir * 2 + 1] = y + 1; }
		}
		else
		{
			ay = rand() % 8; gy = rand() % 8;
			if (rand() % 2 == 0) { ax = rand() % 2; gx = 6 + rand() % 2; }
			else { ax = 6 + rand() % 2; gx = rand() % 2; }
			int x = 2 + rand() % 3;
			for (int ir = 0; ir < 8; ir++) { rx[ir * 2] = x; ry[ir * 2] = ir; rx[ir * 2 + 1] = x+1; ry[ir * 2 + 1] = ir; }
		}
		MakeLab(lab, ax, ay, ax, ay, gx, gy, nr, rx, ry);
		//test
		printf("Test 11: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 11: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 11: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 12 3 block lines
    logfile << "#####\tStarting Test 12...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax, ay, gx, gy;
		nr = 24;
		if (rand() % 2 == 0) //vert
		{
			ax = rand() % 8; gx = rand() % 8;
			if (rand() % 2 == 0) { ay = rand() % 2; gy = 6 + rand() % 2; }
			else { ay = 6 + rand() % 2; gy = rand() % 2; }
			int x = 2 + rand() % 2;
			for (int ir = 0; ir < 8; ir++)
				for (int ik = 0; ik < 3; ik++) { rx[ir * 3 + ik] = ir; ry[ir * 3 + ik] = x+ik; }
		}
		else
		{
			ay = rand() % 8; gy = rand() % 8;
			if (rand() % 2 == 0) { ax = rand() % 2; gx = 6 + rand() % 2; }
			else { ax = 6 + rand() % 2; gx = rand() % 2; }
			int y = 2 + rand() % 2;
			for (int ir = 0; ir < 8; ir++)
				for (int ik = 0; ik < 3; ik++) { rx[ir * 3 + ik] = y + ik; ry[ir * 3 + ik] = ir; }
		}
		MakeLab(lab, ax, ay, ax, ay, gx, gy, nr, rx, ry);
		//test
		printf("Test 12: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 12: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 12: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//Test 13 4 block lines
	logfile << "#####\tStarting Test 13...\n";
	wins = 0; sum = 0;
	for (int i = 0; i < N_TESTS; i++)
	{
		int ax, ay, gx, gy;
		nr = 32;
		if (rand() % 2 == 0) //vert
		{
			ax = rand() % 8; gx = rand() % 8;
			if (rand() % 2 == 0) { ay = rand() % 2; gy = 6 + rand() % 2; }
			else { ay = 6 + rand() % 2; gy = rand() % 2; }
			for (int ir = 0; ir < 8; ir++)
				for (int ik = 0; ik < 4; ik++) { rx[ir * 4 + ik] = ir; ry[ir * 4 + ik] = 2+ik; }
		}
		else
		{
			ay = rand() % 8; gy = rand() % 8;
			if (rand() % 2 == 0) { ax = rand() % 2; gx = 6 + rand() % 2; }
			else { ax = 6 + rand() % 2; gx = rand() % 2; }
			for (int ir = 0; ir < 8; ir++)
				for (int ik = 0; ik < 4; ik++) { rx[ir * 4 + ik] = 2 + ik; ry[ir * 4 + ik] = ir; }
		}
		MakeLab(lab, ax, ay, ax, ay, gx, gy, nr, rx, ry);
		//test
		printf("Test 13: %d/%d             \n", i, N_TESTS);
		int res = GoTest(lab, PRINT_STEPS);
		if (res > 0) { wins++; sum += res; }
		else if(res==-2) StopAll();
		printf("\r\033[A");
	}
	score = 100 * (wins * STEPS_LIMIT - sum) / STEPS_LIMIT / N_TESTS;
	totalscore += score;
	wr = 100 * wins / N_TESTS; as = wins > 0 ? sum / wins : 0;
	printf("Test 13: winrate=%d%% av.steps=%d score=%d\n", wr, as, score);
	logfile << "#####\tTest 13: winrate="<<wr<<"% av.steps=" << as<<" score="<<score<<"\n";

	//end
	cout << "Total score = " << totalscore << endl;
	logfile << "#####\tAll done!\n";
        logfile.close();
	return 0;
}
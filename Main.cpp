#include <iostream>
#include <conio.h>

using namespace std;

#define MAX_Y_SIZE		10
#define MAX_X_SIZE		10

int Map[MAX_Y_SIZE][MAX_X_SIZE] =
{
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

//M
char MapData[10] = { ' ', '#', };

bool bRunning = true;

//C++ compiler¶ó¼­ Áö¿øµÊ.
struct FVector2D
{
	int X;
	int Y;
};

//c style struct ¼±¾ð
typedef struct _CharacterInfo
{
	FVector2D Location;
	char Shape;

	int Attack;
	int HP;
	int Defence;

} FCharacterInfo;

FCharacterInfo PlayerInfo{ 1, 1, 'P' ,30,100,10};
FCharacterInfo MonsterInfo{ 8, 8, 'M' ,30,50,5};

int Key = 0;

int Choese;

//int PlayerX = 1;
//int PlayerY = 1;
//char PlayerShape = 'P';
//
//int MonsterX = 8;
//int MonsterY = 8;
//char MonsterShape = 'M';
int MonterExcuteMoveTick = 15;
int MonsterTickCount = 1;

int NextPlayerX = 0;
int NextPlayerY = 0;
int NextMonsterX = 0;
int NextMonsterY = 0;



//Declare
void Input();
void Render();
void Tick();

bool Battle();


int main(int argc, char* argv[])
{

	while (bRunning)
	{
		Input();
		Tick();
		Render();
	}

	return 0;
}

//Implementaion, Define
void Input()
{
	Key = 0;

	if (_kbhit())
	{
		Key = _getch();
		//Tick
		Key = tolower(Key);
	}
}

void Render()
{
	//Render
	system("cls");
	for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
	{
		for (int X = 0; X < MAX_X_SIZE; ++X)
		{
			if (PlayerInfo.Location.X == X &&
				PlayerInfo.Location.Y == Y)
			{
				cout << PlayerInfo.Shape << " ";
			}
			else if (MonsterInfo.Location.X == X &&
				MonsterInfo.Location.Y == Y)
			{
				cout << MonsterInfo.Shape << " ";
			}
			else
			{
				cout << MapData[Map[Y][X]] << " ";
			}
		}
		cout << endl;
	}

	cout << MonsterInfo.Location.X << ", "
		<< MonsterInfo.Location.Y << endl;
}

void Tick()
{
	NextPlayerX = PlayerInfo.Location.X;
	NextPlayerY = PlayerInfo.Location.Y;
	NextMonsterX = MonsterInfo.Location.X;
	NextMonsterY = MonsterInfo.Location.Y;

	if (Key == 'w')
	{
		NextPlayerY--;
	}
	if (Key == 's')
	{
		NextPlayerY++;
	}
	if (Key == 'a')
	{
		NextPlayerX--;
	}
	if (Key == 'd')
	{
		NextPlayerX++;
	}
	if (Key == 27) //esc
	{
		bRunning = false;
	}

	if (MonsterTickCount % MonterExcuteMoveTick == 0)
	{
		MonsterTickCount = 0;
		int Direction = rand() % 4; // 0 ~ 3

		if (Direction == 0)
		{
			NextMonsterY--;
		}
		else if (Direction == 1)
		{
			NextMonsterY++;
		}
		else if (Direction == 2)
		{
			NextMonsterX--;
		}
		else if (Direction == 3)
		{
			NextMonsterX++;
		}
	}

	//Predict
	if (0 == Map[NextPlayerY][NextPlayerX])
	{
		PlayerInfo.Location.X = NextPlayerX;
		PlayerInfo.Location.Y = NextPlayerY;
	}

	if (0 == Map[NextMonsterY][NextMonsterX])
	{
		MonsterInfo.Location.X = NextMonsterX;
		MonsterInfo.Location.Y = NextMonsterY;
	}

	//Ãæµ¹ ÆÇÁ¤
	if (MonsterInfo.Location.X == PlayerInfo.Location.X &&
		MonsterInfo.Location.Y == PlayerInfo.Location.Y)
	{
		

			//Battle
			//Á×´ø°¡?
			if (Battle() == 2)
			{
				bRunning = false;
				cout << "¹«½ÂºÎ" << endl;

			}
			else if (Battle() == 1)
			{
				bRunning = false;
				cout << "½Â¸®" << endl;

			}
			else if (Battle() == 0)
			{
				bRunning = false;
				cout << "ÆÐ¹è" << endl;
			}
		
	}s

	MonsterTickCount++;
}

bool Battle()
{

	while (PlayerInfo.HP > 0 && MonsterInfo.HP > 0)
	{
		cout << "PlayerHP:" << PlayerInfo.HP << endl;
		cout << "MonsterHP:" << MonsterInfo.HP << endl;

		cout << "1:Attack,2:Defend" << endl;

		float AddtiveEfect = 0.0f;

		cin >> Choese;

		if (Choese == 1)
		{

		}
		else if (Choese == 2)
		{
			AddtiveEfect = 0.3f;
		}
		else 
		{
			cout << "ReTry" << endl;
			continue;
		}

		float PlaterPecent = (float)(rand() % 100 + 1) / 100.0f;
		float MonsterPecent = (float)(rand() % 100 + 1) / 100.0f;

		float RealPercent = (1.0f - AddtiveEfect);
		float PlayerDamage = (MonsterInfo.Attack * MonsterPecent) * RealPercent;
		float MonsterDamage = (PlayerInfo.Attack * PlaterPecent) * RealPercent;
		
		PlayerInfo.HP -= (int)PlayerDamage;
		MonsterInfo.HP -= (int)MonsterDamage;

		PlayerInfo.HP = PlayerInfo.HP < 0 ? 0 : PlayerInfo.HP;
		MonsterInfo.HP = MonsterInfo.HP < 0 ? 0 : MonsterInfo.HP;

		

		
		if (PlayerInfo.HP == 0 && MonsterInfo.HP == 0)
		{
			return 2;
		}
		else if (MonsterInfo.HP == 0)
		{
			return 1;
		}
		else
		{
			return 0;
		}
		

		

	}
	return 0;
}

#include<stdio.h>

const int MAX_MONSTER = 5; // モンスターの種類数
const int MAX_PARTY = 4;   // パーティの最大人数

// 属性
typedef enum Element { FIRE, WATER, WIND, EARTH, LIFE, EMPTY } Element;

// 属性別の記号の配列
const char ELEMENT_SYMBOLS[EMPTY + 1] = { '$','~','@','#','&', ' ' };

// 属性別のカラーコード
const char ELEMENT_COLORS[EMPTY + 1] = { 1, 6, 2, 3, 5, 0 };

// モンスター
typedef struct MONSTER
{
	char* name;
	Element element;
	int maxhp;
	int hp;
	int attack;
	int defense;
} Monster;

// パーティ
typedef struct PARTY
{
	char* playerName;
	Monster* monsters;
	int maxHp;
	int hp;
	int defense;
} Party;

int goDungeon(Party* pParty, Monster* monsters);

int doBattle(char* playerName, Monster* monster);

Party organizeParty(char* playerName, Monster* monsters);

void showParty(Party* pParty);

void printMonsterName(Monster* pMonster);

int main(int argc, char** argv)
{
	// もし起動時のコマンドライン引数の数が異常なら
	if (argc != 2)
	{
		printf("エラー: プレイヤー名を指定して起動してください\n");
		return 1;
	}

	printf("*** Puzzle & Monsters ***\n");

	// パーティの構造体の配列を宣言し、初期化する
	Monster partyMonsters[] = {
		{"朱雀", FIRE,  150, 150, 25, 10},
		{"青龍", WIND,  150, 150, 15, 10},
		{"白虎", EARTH, 150, 150, 20,  5},
		{"玄武", WATER, 150, 150, 20, 15},
	};

	// organizeParty関数を呼び出し、戻り値の構造体をpartyに代入する
	Party party = organizeParty(argv[1], &partyMonsters);

	// モンスターの構造体の配列を宣言し、初期化する
	Monster dungeonMonsters[] = {
		{"スライム",    WATER, 100, 100, 10,  5},
		{"ゴブリン",    EARTH, 200, 200, 20, 15},
		{"オオコウモリ", WIND, 300, 300, 30, 25},
		{"ウェアウルフ", WIND, 400, 400, 40, 30},
		{"ドラゴン",    FIRE,  800, 800, 50, 40}
	};

	int winCount = goDungeon(&party, &dungeonMonsters);
}

// ダンジョン開始から終了までの流れ
int goDungeon(Party* pParty, Monster* monsters)
{
	printf("%sのパーティ(HP=%d)はダンジョンに到着した\n", pParty->playerName, pParty->hp);
	showParty(pParty);

	// 勝利数を格納する変数を準備し０にセットする
	int winCount = 0;

	// バトルを実行する関数を呼び出し、結果を勝利数に足す
	for (int i = 0; i < MAX_MONSTER; i++)
	{
		winCount += doBattle(pParty->playerName, &monsters[i]);
	}

	printf("%sはダンジョンを制覇した！\n", pParty->playerName);

	printf("***GAME CLEAR!***\n");

	printf("倒したモンスター数 = %d", winCount);

	// 勝利数を返す
	return winCount;
}

// バトル開始から終了までの流れ
int doBattle(char* playerName, Monster* monster)
{
	printMonsterName(monster);
	printf("が現れた！\n");

	printMonsterName(monster);
	printf("を倒した！\n");

	return 1;
}

// パーティ編成処理
Party organizeParty(char* playerName, Monster* monsters)
{
	// パーティのHPと防御力の合計を算出する
	int sumHp = 0;
	int sumDefense = 0;
	for (int i = 0; i < MAX_PARTY; i++)
	{
		sumHp += monsters[i].hp;
		sumDefense += monsters[i].defense;
	}

	// パーティの平均防御力を算出する
	int avgDefense = sumDefense / MAX_PARTY;

	Party p = { playerName, monsters, sumHp, sumHp, avgDefense };
	return p;
}

// パーティ情報の表示
void showParty(Party* pParty)
{
	printf("<パーティ編成>------------\n");
	for (int i = 0; i < MAX_PARTY; i++)
	{
		printMonsterName(&(pParty->monsters[i]));
		printf("  HP=%4d 攻撃=%3d 防御=%3d\n", pParty->monsters[i].hp, pParty->monsters[i].attack, pParty->monsters[i].defense);
	}

	printf("---------------------------\n\n");
}

// モンスター名のカラー表示
void printMonsterName(Monster* pMonster)
{
	// モンスターの属性に応じた色と記号を取得する
	char symbol = ELEMENT_SYMBOLS[pMonster->element];

	// モンスター名をカラー表示する
	printf("\x1b[3%dm", ELEMENT_COLORS[pMonster->element]);
	printf("%c%s%c", symbol, pMonster->name, symbol);
	printf("\x1b[0m");
}
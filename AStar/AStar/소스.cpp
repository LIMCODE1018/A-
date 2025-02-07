#include "헤더.h"
#include "resource.h"
using namespace std;

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
HINSTANCE g_hInst;
const char* lpszClass = "A Star";

struct Node
{
	POINT currentLocation;	// 현재 위치
	POINT prevLocation;		// 이전 위치
};

struct Huristic
{
	int movingDist;				// 현재까지 이동한 거리
	float predictionDist;	// 휴리스틱 가중치(노드와 도착지간의 직선거리)
};

// 이진트리에서 검색할때 사용하는 용도
bool operator < (const POINT& lhs, const POINT& rhs)
{
	if (lhs.x == rhs.x)
		return lhs.y < rhs.y;

	return lhs.x < rhs.x;
}

// 우선순위큐에서 heap구조를 만들 때 Node정보는 무시하게 하는용도로 연산자오버로딩
bool operator < (const Node& lhs, const Node& rhs)
{
	return false;
}

// 우선순위큐에서 가장 짧은경로가 될 노드임을 판단하기 위해서
// 현재까지 이동한거리 + 휴리스틱 가중치 값이 가장 작은것이 루트노드가 되게한다.
bool operator < (const Huristic& lhs, const Huristic& rhs)
{
	return (lhs.movingDist + lhs.predictionDist) < (rhs.movingDist + rhs.predictionDist);
}


POINT myPosition = { 0,0 };
POINT moving = { 0,0 };
vector<POINT> vecPath;

char mapData[15][20] = {
{ 1,1,1,0,0,1,1,1,1,1,0,0,0,0,1,1,1,0,1,1 },
{ 1,0,1,1,0,0,1,0,0,1,1,1,1,0,0,1,0,0,0,1 },
{ 1,1,1,1,1,1,1,0,1,1,0,0,1,1,1,1,0,1,1,0 },
{ 0,1,0,0,0,1,1,1,1,0,0,0,1,0,0,1,1,0,1,0 },
{ 1,1,0,1,1,1,1,1,0,0,0,1,1,1,0,0,1,1,0,0 },
{ 1,0,0,0,0,1,0,0,0,0,1,1,0,1,0,1,1,0,0,0 },
{ 1,0,1,1,0,1,1,1,0,0,1,0,0,1,1,1,0,0,0,0 },
{ 1,0,1,0,0,1,0,1,0,0,1,0,0,1,0,0,0,0,1,1 },
{ 1,0,1,1,1,1,0,1,1,0,1,0,0,1,0,0,0,1,1,1 },
{ 1,0,1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,0,1 },
{ 1,0,1,1,0,0,0,1,1,0,0,1,0,1,0,0,0,1,0,1 },
{ 1,0,0,1,1,1,0,1,0,0,0,1,0,1,0,0,0,1,0,1 },
{ 1,0,1,1,0,1,0,1,1,0,1,1,0,1,1,1,0,0,0,1 },
{ 1,0,1,0,0,1,0,0,1,0,1,0,0,1,0,1,1,1,1,1 },
{ 1,1,1,0,1,1,1,1,1,0,1,1,1,1,0,0,0,0,1,1 } };

int dx[] = { 0,-1,1,0 };
int dy[] = { -1,0,0,1 };

// 도착지점 x,y 좌표를 매개변수로 받는다.
vector<POINT> AStar(int targetX, int targetY)
{
	// resultPath: 최종적으로 이동할 경로를 저장하는곳
	vector<POINT> resultPath;

	// openQ: 가능성 있는 노드를 찾는다.(휴리스틱 가중치 기준으로 정렬돼있음)
	// closeQ: 탐색 경로에서 이전에 방문한적 있는 노드들을 저장해둠.
	priority_queue<pair<Huristic, Node>, vector<pair<Huristic, Node>>, greater<pair<Huristic, Node>>> openQ;
	map<POINT, POINT> closeQ; // key: 현재위치, value: 이전위치

	// 큐에 내 위치를 넣고 시작한다.
	pair<Huristic, Node> first;

	first.second.currentLocation = { myPosition.x,myPosition.y };
	first.second.prevLocation = { -1,-1 };
	first.first.movingDist = 0;
	first.first.predictionDist = -1;

	openQ.push(first);

	// AStarAlgorithmCount: BFS탐색과 비교하기 위해서 최종 경로를 찾을때까지 루프반복한 횟수를 측정한다.
	int AStarAlgorithmCount = 0;

	// 가능성있는 노드가 있을때동안 반복한다.
	while (!openQ.empty())
	{
		AStarAlgorithmCount++;

		Node currentNode = openQ.top().second;
		Huristic currentHuristic = openQ.top().first;
		openQ.pop();

		if (closeQ.find(currentNode.currentLocation) != closeQ.end())
			continue;

		closeQ.insert({ currentNode.currentLocation,
						currentNode.prevLocation });

		int x = currentNode.currentLocation.x;
		int y = currentNode.currentLocation.y;

		// 목적지에 도착했을때 반복문 중지
		if (x == targetX && y == targetY)
			break;

		for (int i = 0; i < 4; i++)
		{
			// 다음위치가 전체영역 안쪽일 때
			int nextY = y + dy[i];
			int nextX = x + dx[i];
			if (nextX >= 0 && nextX < 20 && nextY >= 0 && nextY < 15)
			{
				// 길이 아니거나, 이전에 방문한곳일 때는 해당 노드를 무시한다.
				if (mapData[nextY][nextX] != 1 ||
					closeQ.find({ nextX,nextY }) != closeQ.end())
					continue;

				Huristic huristic;
				Node nextNode;

				// 다음위치와 목표위치간의 직선거리를 구해서 휴리스틱가중치로 활용
				int deltaX = nextX - targetX;
				int deltaY = nextY - targetY;
				float directDist = sqrt(deltaX * deltaX + deltaY * deltaY);

				huristic.movingDist = currentHuristic.movingDist + 1;
				huristic.predictionDist = directDist;

				nextNode.currentLocation.x = nextX;
				nextNode.currentLocation.y = nextY;
				nextNode.prevLocation.x = x;
				nextNode.prevLocation.y = y;

				openQ.push({ huristic, nextNode });
			}
		}
	}

	// 도착지까지 가는 경로가 존재할 때 결과벡터에 넣는다.
	if (closeQ.find({ moving.x, moving.y }) != closeQ.end())
	{
		POINT location = { moving.x, moving.y };
		while (location.x != -1)
		{
			resultPath.push_back(location);
			location = closeQ[location];
		}
	}

	// 루프반복횟수 메시지박스로 출력
	char buffer[100] = { 0 };
	sprintf_s(buffer, "%d 회 루프수행", AStarAlgorithmCount);
	MessageBox(0, buffer, "AStar", 0);
	
	return resultPath;
}

vector<POINT> BFS(int yy, int xx)
{
	char path[15][20] = { 0 };
	vector<POINT> retVector;
	queue<POINT> q;
	path[myPosition.y][myPosition.x] = 1;
	q.push(myPosition);

	int count = 0;

	while (!q.empty())
	{
		count++;
		POINT current = q.front();
		q.pop();

		int x = current.x;
		int y = current.y;

		if (x == xx && y == yy)
		{
			break;
		}

		for (int i = 0; i < 4; i++)
		{
			if (x + dx[i] >= 0 && x + dx[i] < 20 && y + dy[i] >= 0 && y + dy[i] < 15)
			{
				if (mapData[y + dy[i]][x + dx[i]] == 1 && path[y + dy[i]][x + dx[i]] == 0)
				{
					path[y + dy[i]][x + dx[i]] = path[y][x] + 1;
					POINT temp = { x + dx[i], y + dy[i] };
					q.push(temp);
				}
			}
		}
	}

	if (path[yy][xx] != 0 && path[yy][xx] != 1)
	{
		POINT p = { xx,yy };
		retVector.push_back(p);
		int cnt = path[yy][xx];
		while (cnt > 1)
		{
			for (int i = 0; i < 4; i++)
			{
				if (p.x + dx[i] >= 0 && p.x + dx[i] < 20 && p.y + dy[i] >= 0 && p.y + dy[i] < 15)
				{
					if (path[p.y + dy[i]][p.x + dx[i]] == cnt - 1)
					{
						p.x += dx[i];
						p.y += dy[i];
						cnt = path[p.y][p.x];
						retVector.push_back(p);
						break;
					}
				}
			}
		}
	}

	char buffer[100] = { 0 };
	sprintf_s(buffer, "%d 회 루프수행", count);
	MessageBox(0, buffer, "BFS", 0);
	return retVector;
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance
	, LPSTR lpszCmdParam, int nCmdShow)
{
	HWND hWnd;
	MSG Message;
	WNDCLASS WndClass;
	g_hInst = hInstance;

	WndClass.cbClsExtra = 0;
	WndClass.cbWndExtra = 0;
	WndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	WndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	WndClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	WndClass.hInstance = hInstance;
	WndClass.lpfnWndProc = (WNDPROC)WndProc;
	WndClass.lpszClassName = lpszClass;
	WndClass.lpszMenuName = NULL;
	WndClass.style = CS_HREDRAW | CS_VREDRAW;
	RegisterClass(&WndClass);

	hWnd = CreateWindow(lpszClass, lpszClass, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, 820, 640,
		NULL, (HMENU)NULL, hInstance, NULL);
	ShowWindow(hWnd, nCmdShow);

	while (true)
	{
		while (PeekMessage(&Message, 0, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&Message);
			DispatchMessage(&Message);
		}

		if (Message.message == WM_QUIT || Message.message == WM_DESTROY)
		{
			break;
		}
	}

	return Message.wParam;
}


LRESULT CALLBACK WndProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam)
{
	HDC hdc;
	PAINTSTRUCT ps;

	HDC MemDC, MemDC2;
	HBITMAP OldBitmap, MyBitmap, Black, Gray, Green, MyChar, MovePoint;

	int x = 0, y = 0;

	switch (iMessage) {
	case WM_CREATE:
		return 0;

	case WM_LBUTTONUP:
		y = HIWORD(lParam);
		x = LOWORD(lParam);

		POINT tempPoint;
		tempPoint.x = x / 40;
		tempPoint.y = y / 40;

		if (tempPoint.x < 0 || tempPoint.x >= 20 || tempPoint.y < 0 || tempPoint.y >= 15)
			return 0;

		if (mapData[tempPoint.y][tempPoint.x] == 0)
			return 0;

		moving = tempPoint;

		vecPath = AStar(moving.y, moving.x);
		//vecPath = BFS(moving.y, moving.x);

		if (!vecPath.empty())
			myPosition = moving;

		RedrawWindow(hWnd, NULL, NULL, 1);

		return 0;

	case WM_RBUTTONUP:
		vecPath.clear();
		RedrawWindow(hWnd, NULL, NULL, 1);
		return 0;

	case WM_PAINT:
		hdc = BeginPaint(hWnd, &ps);

		MemDC = CreateCompatibleDC(hdc);
		MemDC2 = CreateCompatibleDC(hdc);
		MyBitmap = CreateCompatibleBitmap(hdc, 800, 600);
		OldBitmap = (HBITMAP)SelectObject(MemDC2, MyBitmap);

		Black = LoadBitmap(g_hInst, MAKEINTRESOURCE(IDB_Black));
		Gray = LoadBitmap(g_hInst, MAKEINTRESOURCE(IDB_Gray));
		MyChar = LoadBitmap(g_hInst, MAKEINTRESOURCE(IDB_Me));
		Green = LoadBitmap(g_hInst, MAKEINTRESOURCE(IDB_Green));
		MovePoint = LoadBitmap(g_hInst, MAKEINTRESOURCE(IDB_Moving));

		for (y = 0; y < 15; y++)
		{
			for (x = 0; x < 20; x++)
			{
				switch (mapData[y][x])
				{
				case 0:
					SelectObject(MemDC, Black);
					break;
				case 1:
					SelectObject(MemDC, Gray);
					break;
				}
				BitBlt(MemDC2, x * 40, y * 40, x * 40 + 40, y * 40 + 40, MemDC, 0, 0, SRCCOPY);
			}
		}

		SelectObject(MemDC, Green);
		if (!vecPath.empty())
		{
			for (int i = 0; i < vecPath.size(); i++)
			{
				POINT temp = vecPath[i];
				BitBlt(MemDC2, temp.x * 40, temp.y * 40, temp.x * 40 + 40, temp.y * 40 + 40, MemDC, 0, 0, SRCCOPY);
			}
		}

		SelectObject(MemDC, MovePoint);
		BitBlt(MemDC2, moving.x * 40, moving.y * 40,
			moving.x * 40 + 40, moving.y * 40 + 10, MemDC, 0, 0, SRCCOPY);

		SelectObject(MemDC, MyChar);
		BitBlt(MemDC2, myPosition.x * 40 + 10, myPosition.y * 40 + 10,
			myPosition.x * 40 + 30, myPosition.y * 40 + 30, MemDC, 0, 0, SRCCOPY);

		BitBlt(hdc, 0, 0, 800, 600, MemDC2, 0, 0, SRCCOPY);

		SelectObject(MemDC2, OldBitmap);
		DeleteObject(MyBitmap);
		DeleteObject(Black);
		DeleteObject(Gray);
		DeleteDC(MemDC);
		DeleteDC(MemDC2);

		EndPaint(hWnd, &ps);
		return 0;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return(DefWindowProc(hWnd, iMessage, wParam, lParam));
}
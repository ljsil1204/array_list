#include <stdio.h> // 표준 입출력
#include <stdlib.h> // 표준 라이브러리 -> exit() 불러오는 역할
#define MAX_LIST_SIZE 100 //리스트 최대 크기

// 자료형 재정의
typedef int element; // 배열요소를 명시하기 위한 자료형

// 배열과 배열의 사이즈를 구조체로 선언
// size는 배열의 개수
typedef struct {
	element array[MAX_LIST_SIZE];
	int size;
} ArrayListType;


void error(char* message);
void init(ArrayListType* L);
int is_empty(ArrayListType* L);
int is_full(ArrayListType* L);
element get_entry(ArrayListType* L, int pos);
void print_list(ArrayListType* L);
void insert_last(ArrayListType* L, element item);
void insert(ArrayListType* L, int pos, element item);
element delete(ArrayListType* L, int pos);

int main(void) {

	// ArrayListType을 정적으로 생성
	ArrayListType list;

	// 구조체의 원본 값을 수정하기 위해 매개변수로 list 주소 값을 넘긴다.
	init(&list);
	insert(&list, 0, 10); print_list(&list); // 0번째 위치에 10추가 
	insert(&list, 0, 20); print_list(&list); // 0번째 위치에 20추가
	insert(&list, 0, 30); print_list(&list); // 0번째 위치에 30추가
	insert_last(&list, 40); print_list(&list); // 맨끝에 40추가
	delete(&list, 0); print_list(&list); // 0번째 항목 삭제


	// 도전문제 : malloc() 이용하여 동적 생성하고 10,20,30 추가하는 코드 작성하고 테스트
	// <방법> 
	// 1. ArrayList를 포인터로 동적할당한다.+ 예외처리
	// 2. 함수에서 *포인터로 받던 매개변수를 이중포인터로 수정한다. ArrayListType* L -> ArrayListType** L
	// => (ArrayListType *) 이라는 포인터 구조체형을 매개변수로 받기 때문에
	// 3. 구조체의 멤버변수에 접근하는 경우, ArrayListType * 포인터 공간이기 때문에 L->size를 (*L) -> size로 수정해야한다.

	// ArrayListType 동적할당
	// ArrayListType * list_dynamic = (ArrayListType * ) malloc(sizeof(ArrayListType));

	// ArrayListType 동적할당 예외처리 - 메모리 할당 가능여부 체크
	// if(list_dynamic == NULL){
	//     printf("메모리 부족!");
	//     exit(1);
	// }

	// init(&list_dynamic);
	// insert(&list_dynamic, 0, 10); print_list(&list_dynamic);
	// insert(&list_dynamic, 0, 20); print_list(&list_dynamic);
	// insert(&list_dynamic, 0, 30); print_list(&list_dynamic);


	return 0;
}

//오류처리함수
void error(char* message) {
	fprintf(stderr, "%s\n", message); // 에러 출력
	exit(1);
}

//리스트 초기화 함수
void init(ArrayListType* L) {
	L->size = 0; // 구조체 배열사이즈를 0으로 초기화 => 연산 수행 시, 사용하기 위해
}

// 리스트가 비어있으면 1을 반환
// 그렇지 않으면 0을 반환
// 언더플로우 검사
int is_empty(ArrayListType* L) {
	return L->size == 0;
}

// 리스트가 가득 차 있으면 1을 반환
// 그렇지 않으면 1을 반환
// 오버플로우 검사
int is_full(ArrayListType* L) {
	return L->size == MAX_LIST_SIZE;
}

// 임의 위치의 배열 요소 값 반환
// pos는 출력하기 원하는 배열 인덱스값
element get_entry(ArrayListType* L, int pos) {
	if (pos < 0 || pos >= L->size) { // pos가 0보다 작거나 size보다 같거나 크면 오류 => 배열 범위 벗어남
		error("위치 오류");
	}

	return L->array[pos];
}


// 리스트 출력 함수 정의
void print_list(ArrayListType* L) {
	int i;
	for (i = 0; i < L->size; i++) {
		printf("%d->", L->array[i]);
	}
	printf("\n");
}

//리스트 맨끝 항목 추가
void insert_last(ArrayListType* L, element item) {
	if (L->size >= MAX_LIST_SIZE) { // size가 실제 배열 개수보다 같거나 크면 => 오버플로우
		error("리스트오버플로우");
	}

	// 정상범위라면 -> 1. 리스트 끝에 요소 추가 2. size에 후위연산자 실행되어 size값 +1
	// 왜 size를 인덱스로 넣는가? size는 배열 개수, 즉 size = 마지막 인덱스 + 1 이기 때문에
	L->array[L->size++] = item;
}

//리스트 임의의 위치에 배열 요소 삽입 
void insert(ArrayListType* L, int pos, element item) {
	// 1. is_full함수로 배열 사이즈가 100인지 검사 -> 넘으면 오버플로우
	// 2. pos가 0보다 같거나 큰 가? -> 0보다 작으면 범위 잘못됨 
	// 3. pos가 size(배열 현재 개수)보다 작거나 같은 가? 
	//    -> 배열은 연속적으로 저장되어야하는 공간이기 때문에. 크면 중간에 빈공간이 발생할 수 있어 오류가 생길 수 있다.
	if (!is_full(L) && (pos >= 0) && (pos <= L->size)) {

		// L->size - 1 : 배열 마지막 인덱스
		// i는 마지막 인덱스부터 삽입하고자 하는 위치(pos)까지 내려온다. 
		// -> 맨끝부터 배열을 한칸식 뒤로 이동시켜야 하기 때문에
		for (int i = (L->size - 1); i >= pos; i--) {
			L->array[i + 1] = L->array[i]; // 배열 값 한칸 씩 뒤로 이동
		}
		L->array[pos] = item; // 삽입하고자 하는 위치에 값 삽입
		L->size++; // 배열개수 1개 늘리기
	}
}

// 삭제 연산
element delete(ArrayListType* L, int pos) {
	element item;

	// pos가 0보다 작거나 size보다 크다면 범위오류
	if (pos < 0 || pos >= L->size) {
		error("위치오류");
	}

	// 삭제하고자 하는 값 반환하기 위해 변수에 저장
	item = L->array[pos];

	// 삭제하고 하는 위치(pos)부터 마지막인덱스(L->size)까지 증가하며 반복
	for (int i = pos; i < (L->size - 1); i++) {
		L->array[i] = L->array[i + 1]; // i값 즉, 삭제위치부터 뒤에 값들을 앞으로 옮기기 
	}

	L->size--; // 배열개수 -1
	return item;
}

// 복습할 때 해보기!
// 도전문제 : insert_first(list, item) 구현


// 퀴즈 : clear(list) 구현

// 퀴즈 : replace(list, pos, item) 구현

// 퀴즈 : get_length(list) 구현



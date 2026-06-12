# DataPersistence PoC

## 구현 순서

| 순번 | POC | 상태 |
|------|-----|------|
| 1 | ConsoleMVC | 완료 |
| **2** | **DataPersistence** ← 현재 | 🔨 |
| 3 | DataMonitor | 대기 |
| 4 | DummyDataGenerator | 대기 |

### 참고 사항 (ConsoleMVC)
- 폴더 구조, `main.cpp` Debug/Release 분기, UTF-8 with BOM 인코딩 규칙을 그대로 적용
- `IRepository` 인터페이스 설계는 이후 DataMonitor / DummyDataGenerator / SampleOrderSystem이 동일 구조로 재사용

---

## 프로젝트 개요

S-Semi 시료 생산주문관리 시스템의 PoC 2단계.  
JSON 파일 기반 데이터 영속성 처리 구조를 검증하는 구현.

- **Repository**: `DataPersistence-badgoofy`
- **목적**: JSON 포맷으로 데이터 저장·불러오기 구조 구현, CRUD 포함
- **조건**: 애플리케이션 재실행 후에도 데이터가 유지되어야 함

---

## 기술 스택

| 항목 | 내용 |
|------|------|
| 언어 | C++20 |
| IDE | Visual Studio 2022 (툴셋 v145) |
| 솔루션 | `DataPersistence.slnx` |
| 프로젝트 | `DataPersistence.vcxproj` |
| 플랫폼 | x64 / Win32, Debug / Release |
| 테스트 | gmock 1.11.0 (NuGet, `packages\gmock.1.11.0`) |
| JSON 파서 | nlohmann/json (헤더온리, `include/nlohmann/json.hpp`) |
| DB | JSON 파일 (별도 DB 서버 없음) |

---

## 아키텍처

```
DataPersistence/
├── model/           # 데이터 구조 정의 (Sample, Order 등)
├── repository/      # JSON 파일 읽기/쓰기 (IRepository 인터페이스 + 구현)
├── test/            # gmock 기반 단위 테스트
└── main.cpp         # 진입점 (CRUD 동작 시연)
```

---

## 구현 범위 (PoC)

- [ ] 데이터 모델 구조체 정의 (예: `Sample`, `Order`)
- [ ] JSON 직렬화 / 역직렬화 (`nlohmann::json` 사용)
- [ ] Create / Read / Update / Delete 구현
- [ ] 파일 경로 설정 및 파일 없을 때 초기화 처리
- [ ] 재실행 후 데이터 유지 확인
- [ ] gmock 기반 Repository 단위 테스트

---

## 빌드 규칙

- **Debug 빌드 시 단위 테스트 자동 실행**: `main.cpp`의 Debug 조건부 컴파일로 `RUN_ALL_TESTS()` 호출
- **소스 파일 인코딩**: 모든 `.cpp` / `.h` 파일은 **UTF-8 with BOM** (서명 있는 UTF-8) 저장 — 한글 출력 깨짐 방지

```cpp
// main.cpp 구조 예시
int main(int argc, char** argv) {
#ifdef _DEBUG
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
#else
    // 실제 앱 실행
#endif
}
```

---

## 테스트 가이드

- 테스트 파일은 `test/` 디렉토리에 작성
- gmock 헤더: `#include <gmock/gmock.h>`
- `IRepository` 인터페이스를 Mock으로 대체하여 상위 레이어 격리 테스트
- 실제 파일 I/O 테스트는 임시 경로 사용 후 teardown에서 삭제

---

## nlohmann/json 사용 가이드

- 헤더 인클루드: `#include <nlohmann/json.hpp>`
- 네임스페이스 별칭 권장: `using json = nlohmann::json;`
- 직렬화: `json j = obj;` (구조체에 `to_json` / `from_json` 프리 함수 정의)
- 역직렬화: `auto obj = j.get<T>();`
- 파일 읽기 예시:
  ```cpp
  std::ifstream f("data.json");
  json data = json::parse(f);
  ```
- 파일 쓰기 예시:
  ```cpp
  std::ofstream f("data.json");
  f << data.dump(4);
  ```
- 파싱 예외: `json::parse_error` 를 catch하여 Repository 내부에서 처리

---

## 코드 작성 원칙

- 파일 I/O 로직은 Repository 레이어에 캡슐화, 외부에 노출 금지
- JSON 파싱 오류 / 파일 없음 등 예외 상황은 Repository 내부에서 처리
- 데이터 모델(Model)은 JSON 포맷에 의존하지 않도록 분리 (`to_json`/`from_json`은 repository 레이어에 위치)
- 이 PoC의 Repository 구조는 본 프로젝트(S-Semi)에 그대로 적용됨

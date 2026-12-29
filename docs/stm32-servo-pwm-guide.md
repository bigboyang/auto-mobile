# STM32로 서보 모터 돌리기: 기초부터 전체 코드까지

NUCLEO-F446RE 보드로 MG996R 서보를 돌리는 데 쓴 **모든 개념, 설정, 코드**를 설명하는 책이다. 전기, C 언어, STM32를 몰라도 앞에서부터 읽으면 이해할 수 있게 썼다. 숫자와 코드는 이 프로젝트(`auto-mobile.ioc`, `Core/`)의 실제 값이다.

**읽는 법**
- 처음이라면 1장부터 차례로 읽는다. 장 끝의 확인 문제에 답할 수 있으면 다음 장으로 간다.
- 기초를 안다면 2부부터 읽는다. 모르는 말은 [부록 A 용어 사전](#부록-a-용어-사전)에서 찾는다.
- 문제가 생겼다면 [16장 문제 해결](#16-문제-해결)로 바로 간다.

| 부 | 장 |
|---|---|
| **1부 기초** | [1. 전기 기초](#1-전기-기초) · [2. 칩과 레지스터](#2-칩과-레지스터) · [3. C 언어 기초](#3-c-언어-기초) |
| **2부 원리** | [4. 전체 흐름](#4-전체-흐름) · [5. 보드와 핀](#5-보드와-핀) · [6. 전원과 배선](#6-전원과-배선) · [7. PWM](#7-pwm) · [8. 서보 신호](#8-서보-신호) |
| **3부 CubeMX 설정** | [9. 클럭 설정](#9-클럭-설정) · [10. GPIO 설정](#10-gpio-설정) · [11. 타이머 설정](#11-타이머-설정) |
| **4부 코드** | [12. 코드의 구조](#12-코드의-구조) · [13. 초기화 코드](#13-초기화-코드) · [14. 모터를 돌리는 코드](#14-모터를-돌리는-코드) · [15. 빌드와 업로드](#15-빌드와-업로드) |
| **5부 실전** | [16. 문제 해결](#16-문제-해결) · [17. 종합 연습 문제](#17-종합-연습-문제) |
| **부록** | [A. 용어 사전](#부록-a-용어-사전) · [B. main.c 전체 코드](#부록-b-mainc-전체-코드) · [C. 설정값 한 장 요약](#부록-c-설정값-한-장-요약) |

---

# 1부 기초

## 1. 전기 기초

![전류가 도는 길과 전압, 전류, 저항, 전력](images/12-electric.png)

### 전압, 전류, 저항, 전력
전기는 물에 비유하면 쉽다.

| 말 | 단위 | 뜻 | 물에 비유 |
|---|---|---|---|
| **전압** | V (볼트) | 전류를 미는 힘 | 수압 |
| **전류** | A (암페어) | 실제로 흐르는 양. 1A = 1000mA | 물의 양 |
| **저항** | Ω (옴) | 흐름을 막는 정도 | 좁은 관 |
| **전력** | W (와트) | 1초에 쓰는 에너지. 전압 × 전류 | 물레방아를 돌리는 힘 |

전원이 "5V 3A"라면 **5V를 유지하면서 최대 3A까지 줄 수 있다**는 뜻이다. 항상 3A가 흐르는 것은 아니다. 얼마나 흐를지는 연결한 장치가 정한다. 그래서 전압은 맞춰야 하고, 전류 용량은 넉넉할수록 좋다.

### 전류가 모자라면 전압이 떨어진다
장치가 전원의 한계보다 많은 전류를 쓰려고 하면 전압이 내려간다. 수도꼭지를 여러 개 틀면 물살이 약해지는 것과 같다.

가는 전선이나 헐거운 접촉도 저항이 되어 전압을 떨어뜨린다. 떨어지는 전압은 `전류 × 저항`이다. 예를 들어 2A가 흐르는 길에 0.5Ω이 있으면 1V가 사라져, 5V 전원인데 서보에는 4V만 도착한다.

### GND: 전압의 기준점
**GND**(그라운드)는 0V로 정한 기준점이고, 전류가 전원으로 돌아가는 길이다. 전압은 두 지점의 **차이**라서 기준이 필요하다. "3층 높이"라고 할 때 1층이 어디인지 정해야 하는 것과 같다.

보드와 서보가 다른 전원을 쓰면서 GND를 연결하지 않으면 기준이 서로 다르다. 보드가 3.3V를 내보내도 서보는 그것이 몇 V인지 알 수 없다. 그래서 **전원이 달라도 GND는 반드시 함께 연결한다.**

### 디지털 신호
디지털 핀은 두 상태만 낸다. 이 보드에서는 **HIGH가 약 3.3V, LOW가 0V**다. 이 둘을 시간에 맞춰 바꾸면 정보를 보낼 수 있다. 7장에서 배울 PWM이 바로 그런 방법이다.

잠깐 HIGH가 됐다가 LOW로 돌아오는 신호를 **펄스**라고 한다.

### 시간과 주파수
신호는 아주 짧은 시간에 바뀌므로 초보다 작은 단위를 쓴다.

| 단위 | 뜻 |
|---|---|
| **ms** (밀리초) | 1000분의 1초. 1초 = 1000ms |
| **µs** (마이크로초) | 100만분의 1초. 1ms = 1000µs |

같은 신호가 한 번 반복되는 데 걸리는 시간을 **주기**, 1초에 반복되는 횟수를 **주파수**라고 한다. 주파수의 단위는 **Hz**(헤르츠)다.

```
주파수 = 1초 ÷ 주기
주기 20ms → 1000ms ÷ 20ms = 50Hz (1초에 50번)
```

1MHz(메가헤르츠)는 100만 Hz, 1kHz(킬로헤르츠)는 1000Hz다.

> **핵심 정리**
> - 전압은 맞추고, 전류 용량은 넉넉하게 고른다.
> - 전류가 모자라거나 접촉이 나쁘면 전압이 떨어진다.
> - 전원이 여러 개여도 GND는 하나로 잇는다.

**확인 문제**: 5V 0.5A 전원에 순간적으로 2A가 필요한 모터를 연결하면 어떻게 될까?

<details><summary>답</summary>전원이 2A를 주지 못해 전압이 떨어진다. 모터가 떨거나, 같은 전원을 쓰는 보드가 꺼질 수 있다.</details>

## 2. 칩과 레지스터

### 마이크로컨트롤러란
**마이크로컨트롤러**(MCU)는 계산하는 회로, 기억 장치, 핀을 다루는 회로를 칩 하나에 모은 작은 컴퓨터다. STM32F446RE가 그 칩이고, NUCLEO-F446RE는 이 칩을 쉽게 쓰도록 USB와 핀을 붙인 보드다.

![STM32F446RE 칩 안의 구성](images/13-mcu.png)

| 부분 | 역할 |
|---|---|
| **CPU** | 프로그램의 명령을 하나씩 실행한다 |
| **Flash** | 프로그램을 저장한다. 전원을 꺼도 남는다 |
| **RAM** | 실행 중에 바뀌는 값을 둔다. 전원을 끄면 사라진다 |
| **주변장치** | 타이머, 통신처럼 정해진 일을 맡는 회로. CPU와 **동시에** 움직인다 |
| **버스** | 각 부분이 값을 주고받는 통로 |

이 책에서 쓰는 주변장치는 세 가지다.
- **RCC**: 각 회로에 클럭(박자)을 나눠 준다. 클럭을 받지 못한 회로는 멈춰 있다.
- **GPIO**: 핀을 입력이나 출력으로 다룬다.
- **TIM4**: 시간을 세어 서보에 보낼 신호(PWM, 7장)를 만든다. TIM은 타이머(Timer)의 줄임말이다.

### 레지스터: 회로를 조종하는 스위치 판
**레지스터**는 주변장치 안에 있는 특별한 기억 칸이다. 칸마다 주소가 있고, 여기에 숫자를 쓰면 회로의 동작이 바뀐다. STM32 프로그래밍은 결국 **알맞은 레지스터에 알맞은 숫자를 쓰는 일**이다.

예를 들어 타이머에는 `CCR1`이라는 레지스터가 있고, 여기에 쓴 숫자가 신호의 길이를 정한다. 자세한 뜻은 7장에서 배운다. 지금은 **코드 한 줄이 어떤 칸의 숫자를 바꾼다**는 것만 보면 된다.

![CCR1 레지스터에 1500을 쓰는 과정](images/14-register.png)

그림의 `0x`는 뒤의 숫자가 **십육진수**라는 표시다. 컴퓨터는 0이나 1을 담는 칸(**비트**)으로 값을 저장하고, 비트 8개를 묶어 **바이트**라고 한다. 십육진수는 비트 4개를 숫자 하나로 줄여 쓸 수 있어서 주소와 레지스터 값은 보통 십육진수로 적는다.

우리가 레지스터 주소를 외우지는 않는다. **HAL**(Hardware Abstraction Layer)이라는 ST의 함수 모음이 대신 써 준다. `HAL_`로 시작하는 함수가 여기에 속한다.

> **핵심 정리**
> - CPU는 명령을 실행하고, 타이머 같은 주변장치는 옆에서 따로 일한다.
> - 레지스터에 숫자를 쓰면 회로가 움직인다. HAL은 그 일을 쉽게 해 준다.

**확인 문제**: CPU가 다른 일을 하는 동안에도 PWM 신호가 끊기지 않는 이유는?

<details><summary>답</summary>신호는 CPU가 아니라 주변장치인 TIM4 회로가 만들기 때문이다. CPU는 속도를 바꿀 때만 레지스터 값을 고친다.</details>

## 3. C 언어 기초

이 프로젝트의 코드를 읽는 데 필요한 문법만 모았다.

### 주석
```c
// 한 줄 설명
/* 여러 줄도 되는 설명 */
```
사람이 읽는 설명이고, 칩은 실행하지 않는다.

### 변수와 자료형
```c
uint32_t i = 0;
```
**변수**는 값을 담는 이름 붙은 칸이다. 위 줄은 "`i`라는 칸을 만들고 0을 넣어라"라는 뜻이다. 앞의 `uint32_t`는 **자료형**으로, 칸의 크기와 종류를 정한다.

| 자료형 | 뜻 | 담을 수 있는 값 |
|---|---|---|
| `uint8_t` | 부호 없는 8비트 정수 | 0 ~ 255 |
| `uint16_t` | 부호 없는 16비트 정수 | 0 ~ 65,535 |
| `uint32_t` | 부호 없는 32비트 정수 | 0 ~ 약 42억 |
| `int` | 부호 있는 정수 | 음수도 가능 |

`=`는 "같다"가 아니라 **"오른쪽 값을 왼쪽에 넣어라"**다. 같은지 비교할 때는 `==`, 다른지 비교할 때는 `!=`를 쓴다. 문장은 `;`로 끝낸다.

### 배열
```c
static const uint16_t steps_us[] = {1500, 1700, 1500, 1300};
```
**배열**은 같은 종류의 값을 줄지어 담는다. 순서는 **0부터** 센다. `steps_us[0]`은 1500, `steps_us[1]`은 1700이다.
- `const`: 값을 바꾸지 않겠다는 약속
- `static`: 함수 안에서 매번 새로 만들지 않고 하나만 두고 계속 씀

### 함수
```c
HAL_Delay(2000);
```
**함수**는 이름을 붙여 둔 작업 묶음이다. 이름 뒤 괄호에 필요한 값(**인자**)을 넣어 **호출**한다. 직접 만들 때는 이렇게 쓴다.

```c
int add(int a, int b)
{
  return a + b;
}
```
맨 앞의 `int`는 결과의 자료형이고, `return`은 결과를 돌려주며 함수를 끝낸다. 결과가 없으면 `void`라고 쓴다.

함수를 쓰기 전에 "이런 함수가 있다"고 미리 알리는 줄을 **함수 원형**이라고 한다. `void SystemClock_Config(void);`가 그 예다.

### 조건문과 반복문
```c
if (a == 1) { /* a가 1이면 실행 */ }
else if (a == 2) { /* 1은 아니고 2이면 실행 */ }
else { /* 둘 다 아니면 실행 */ }

while (1) { /* 조건이 참인 동안 반복. 1은 항상 참이라 영원히 반복 */ }

for (uint32_t i = 0; i < 4; i++) { /* i가 0, 1, 2, 3일 때 한 번씩, 모두 4번 */ }
```
`for`의 괄호 안은 **시작; 계속할 조건; 한 번 돌 때마다 할 일** 순서다. `i++`는 `i`를 1 늘린다.

### 구조체
```c
GPIO_InitTypeDef GPIO_InitStruct = {0};
GPIO_InitStruct.Pin = SERVO_L_Pin;
```
**구조체**는 관련 있는 값을 한 묶음으로 만든 것이다. 설정 신청서라고 생각하면 된다. `GPIO_InitTypeDef`가 신청서 양식이고, `GPIO_InitStruct`는 그 양식의 종이 한 장이다. `= {0}`은 모든 칸을 0으로 비우고, `.`으로 칸을 골라 채운다.

### 포인터와 `&`
```c
HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
```
`&`는 **"그 변수가 있는 주소"**라는 뜻이다. 구조체를 통째로 복사해 넘기지 않고 "여기 있는 것을 써라"라고 주소만 알려 준다. 주소를 담는 변수를 **포인터**라고 한다. 포인터가 가리키는 구조체의 칸은 `.` 대신 `->`로 고른다.

### 매크로와 `#include`
```c
#include "main.h"
#define SERVO_L_Pin GPIO_PIN_6
```
`#`으로 시작하는 줄은 빌드 전에 처리된다.
- `#include`: 다른 파일의 내용을 가져온다. `.h` 파일(**헤더**)에는 함수 원형과 이름 정의가 들어 있다.
- `#define`: 이름에 값이나 코드를 붙인다. 이것을 **매크로**라고 한다. 위 줄 다음부터 `SERVO_L_Pin`은 `GPIO_PIN_6`으로 바뀐다.

### 비트 OR `|`
```c
GPIO_InitStruct.Pin = SERVO_L_Pin|SERVO_R_Pin;
```
핀마다 비트가 하나씩 배정돼 있다. `|`는 두 값의 켜진 비트를 합쳐 "6번 핀과 7번 핀 둘 다"라는 값을 만든다.

> **핵심 정리**: `=`는 넣기, `.`은 칸 고르기, `&`는 주소, `|`는 합치기, `#define`은 이름 붙이기.

**확인 문제**: `for (uint32_t i = 0; i < 4; i++)` 안에서 `steps_us[i]`는 어떤 값을 차례로 꺼낼까?

<details><summary>답</summary>1500, 1700, 1500, 1300</details>

---

# 2부 원리

## 4. 전체 흐름
![CubeMX 설정, 코드 작성, 빌드, 업로드, 실행의 다섯 단계](images/01-flow.png)

아두이노는 한 프로그램이 대부분을 알아서 해 준다. STM32는 **칩을 어떻게 쓸지 정하는 일**과 **동작을 코드로 쓰는 일**이 나뉘어 있다.

| 하는 일 | 아두이노 | STM32 |
|---|---|---|
| 핀 역할 정하기 | `servo.attach(10)` | CubeMX에서 PB6을 `TIM4_CH1`로 지정 |
| 신호 시작 | `attach`가 함께 처리 | `HAL_TIM_PWM_Start()` |
| 속도 명령 | `servo.writeMicroseconds(1700)` | `__HAL_TIM_SET_COMPARE(..., 1700)` |
| 업로드 | Arduino IDE | CubeIDE |

- **CubeMX**: 핀과 클럭을 그림으로 설정하면 초기화 코드를 만들어 주는 프로그램
- **CubeIDE**: 코드를 쓰고, 빌드하고, 보드에 올리는 프로그램
- **HAL**: ST가 제공하는 함수 모음. `HAL_`로 시작하는 함수가 여기 속한다

> **핵심 정리**: 설정은 CubeMX, 동작은 `main.c`, 칩에 넣는 일은 CubeIDE가 맡는다.

**확인 문제**: PB6을 PWM 핀으로 정하는 일은 CubeMX와 `main.c` 중 어디에서 할까?

<details><summary>답</summary>CubeMX. 그 결과로 초기화 코드가 자동으로 만들어진다.</details>

## 5. 보드와 핀
![Nucleo 보드 윗면에서 5V, GND, D10 위치](images/02-board.png)

*출처: ST UM1724 Rev 17, Figure 3. 색 표시는 추가한 것이다.*

보드는 두 부분으로 나뉜다. USB가 있는 위쪽은 **ST-LINK**로, Mac에서 받은 프로그램을 칩에 써 준다. 아래쪽 가운데의 큰 칩이 우리가 프로그래밍하는 **STM32F446RE**다.

### 핀 이름이 두 개인 이유
같은 핀을 보드에서는 `D10`, 칩에서는 `PB6`이라고 부른다.

- **D10**: 아두이노와 호환되도록 보드에 붙인 자리 이름
- **PB6**: 칩의 실제 핀 이름. B 포트의 6번이라는 뜻이고, CubeMX와 코드에서는 이 이름을 쓴다

![NUCLEO-F446RE의 핀 이름 대응표](images/03-pinout.png)

*출처: ST UM1724 Rev 17, Figure 24. 분홍색은 아두이노 이름, 파란색은 칩 핀 이름이다.*

| 용도 | 칩 핀 | 보드 위치 |
|---|---|---|
| 왼쪽 서보 신호 | PB6 | D10 (CN5, 위에서 8번째) |
| 오른쪽 서보 신호 | PB7 | CN7의 21번 |
| 초록 LED (LD2) | PA5 | 보드에 연결돼 있음 |

> **핵심 정리**: 보드의 D10과 칩의 PB6은 같은 핀이다. 코드에서는 PB6을 쓴다.

**확인 문제**: PA5는 무슨 포트의 몇 번 핀일까?

<details><summary>답</summary>A 포트의 5번 핀. 보드의 초록 LED(LD2)에 연결돼 있다.</details>

## 6. 전원과 배선
**신호와 전원은 다르다.** 이 자료에서 가장 중요한 내용이다.

| | 신호 (주황 선) | 전원 (빨강 선) |
|---|---|---|
| 역할 | "이 속도로 돌아라"라는 명령 | 모터를 실제로 돌리는 힘 |
| 전류 | 아주 작음 | 서보 1개가 멈춰 걸리면 최대 약 2.5A |
| 주는 곳 | STM32 핀 | 외부 전원 |

수도에 비유하면 신호는 밸브를 돌리는 손이고, 전원은 수도관의 물이다. 손이 아무리 잘 움직여도 물이 모자라면 나오지 않는다.

![외부 전원을 쓰는 서보 배선도](images/04-wiring.png)

1. 배선은 **USB와 외부 전원을 모두 끈 상태**에서 한다.
2. 외부 전원은 AA 건전지 4개(약 6V)나 5V 3A 이상 어댑터를 쓴다. 서보 1개 기준이고, 2개를 함께 쓰면 최대 약 5A이므로 5V 6A 이상을 고른다. 판매처 자료의 허용 범위는 4.8~6.6V다. 9V 건전지는 쓰지 않는다.
3. 외부 전원의 +를 Nucleo의 5V에 연결하지 않는다.
4. **GND는 Nucleo, 서보, 외부 전원을 모두 연결한다.** 전압은 두 지점의 차이라서, 기준점(GND)이 같아야 서보가 3.3V 신호를 알아본다.

선 색은 제품마다 다를 수 있다. 꽂기 전에 제품 설명에서 가운데 선이 전원인지 확인한다.

> **핵심 정리**: 신호는 STM32에서, 힘은 외부 전원에서, GND는 모두 함께.

**확인 문제**: 외부 전원의 +와 −를 서보에만 연결하고 Nucleo와는 아무것도 잇지 않으면 왜 안 될까?

<details><summary>답</summary>GND가 이어지지 않아 기준점이 다르다. 서보가 Nucleo의 신호를 제대로 읽지 못한다.</details>

## 7. PWM

### 타이머가 하는 일
**타이머**는 일정한 박자에 맞춰 숫자를 하나씩 올리는 회로다. 끝까지 세면 0으로 돌아가 다시 센다. 숫자를 하나 올리는 데 걸리는 시간을 **1틱**이라고 한다.

| 이름 | 뜻 | 이 프로젝트 값 | 비유 |
|---|---|---|---|
| **PSC** (Prescaler) | 들어온 박자를 몇 분의 1로 줄일지 | 89 | 눈금 간격 |
| **CNT** (Counter) | 지금까지 센 값 | 0~19999 반복 | 초침 위치 |
| **ARR** (Auto-Reload) | 어디까지 세고 0으로 돌아갈지 | 19999 | 한 바퀴 길이 |
| **CCR** (Capture/Compare) | 출력을 바꿀 기준값 | 1300 / 1500 / 1700 | 알람 위치 |

값을 왜 이렇게 정했는지는 [11장](#11-타이머-설정)에서 계산한다.

### PWM이 만들어지는 과정
**PWM**(Pulse Width Modulation, 펄스 폭 변조)은 켜고 끄기를 빠르게 반복하면서 **켜져 있는 시간**을 조절하는 방법이다. 디지털 핀은 0V와 3.3V만 낼 수 있지만, 켜진 시간의 길이로 여러 값을 표현할 수 있다.

타이머가 CNT와 CCR을 비교해 이 신호를 자동으로 만든다. 타이머 하나에는 이런 출력이 여러 개 있고, 각각을 **채널**(CH)이라고 한다. TIM4의 채널 1은 PB6, 채널 2는 PB7로 나온다. 채널마다 CCR이 따로 있어서(CCR1, CCR2) 주기는 같아도 펄스 길이는 다르게 줄 수 있다.

![카운터가 CCR보다 작은 동안 출력이 HIGH가 되는 원리](images/06-timer-pwm.png)

- CNT가 CCR보다 **작으면 HIGH**, 크거나 같으면 LOW가 나온다.
- CCR을 키우면 켜진 시간이 길어진다.
- ARR은 반복 주기를 정한다. CCR을 바꿔도 주기는 그대로다.

### 듀티비
**듀티비**는 한 주기 중 켜져 있는 시간의 비율이다.

```
듀티비 = CCR ÷ (ARR + 1)
1500 ÷ 20000 = 7.5%
```

![듀티비 25, 50, 75퍼센트 비교](images/07-duty.png)

LED 밝기나 일반 DC 모터의 속도는 이 **평균값**으로 조절한다. 서보는 다르다. 8장에서 본다.

> **핵심 정리**: ARR은 반복 주기를, CCR은 켜져 있는 시간을 정한다.

**확인 문제**: ARR이 19999이고 CCR이 10000이면 듀티비는?

<details><summary>답</summary>10000 ÷ 20000 = 50%</details>

## 8. 서보 신호
서보 안에는 모터와 함께 신호를 해석하는 **제어 회로**가 들어 있다. 이 회로는 평균 전압이 아니라 **펄스 하나의 길이**를 잰다.

![펄스 길이 1.3, 1.5, 1.7ms에 따른 서보 동작](images/08-servo-pulse.png)

360도 연속회전 서보는 펄스 길이를 이렇게 받아들인다.

- **1.5ms**: 정지
- **1.5ms에서 멀어질수록**: 더 빠르게 회전
- **1.5ms보다 짧은지 긴지**: 회전 방향

실제 정지 지점은 서보마다 조금 다르다. 1500에서 천천히 돈다면 1490, 1510처럼 조금씩 바꾸며 멈추는 값을 찾는다.

> **일반 서보와 구분하기**: 각도형(180도) MG996R은 같은 신호를 **각도**로 받아들인다. 1500은 가운데 각도이고, 1700은 조금 움직인 뒤 멈추는 명령이다. 계속 돌지 않고 조금만 움직인다면 각도형일 가능성이 크다.

### 일반 DC 모터와 다른 점

| | MG996R 서보 | 일반 DC 모터 |
|---|---|---|
| 드라이버 | 안에 들어 있음 | BTS7960 같은 드라이버가 따로 필요 |
| PWM의 의미 | 펄스 길이 = 명령 | 듀티비 = 힘과 속도 |
| 주파수 | 50Hz | 이 프로젝트는 20kHz (TIM3) |
| 방향 | 1500보다 크거나 작게 | 드라이버 입력을 바꿈 |

나중에 24V 모터로 바꿔도 타이머, CCR, 듀티비 개념은 그대로 쓴다.

> **핵심 정리**: 서보는 평균 전압이 아니라 펄스 길이를 읽는다. 1.5ms가 정지다.

**확인 문제**: 연속회전 서보에 1.6ms와 1.7ms 중 어느 펄스를 보내야 더 빨리 돌까?

<details><summary>답</summary>1.7ms. 정지점 1.5ms에서 더 멀다.</details>

---

# 3부 CubeMX 설정

이 프로젝트의 설정은 이미 되어 있다. `auto-mobile.ioc`를 CubeMX로 열어 이 책과 비교하며 읽으면 좋다. 순서는 **클럭 → 핀 → 타이머**다. 타이머 계산에 클럭이 필요하기 때문이다.

프로젝트를 처음 만든다면 보드 선택에서 **NUCLEO-F446RE**를 고른다.

## 9. 클럭 설정

**클럭**은 칩의 박자다. 1MHz는 1초에 100만 번 뛰는 박자이고, 한 박자는 1µs(100만분의 1초)다. CubeMX에서는 두 곳을 설정한다.

### ① 입력 고르기: System Core > RCC
- **High Speed Clock (HSE)**: `BYPASS Clock Source`

**HSE**는 칩 밖에서 들어오는 빠른 클럭이다. Nucleo에서는 위쪽 ST-LINK 회로가 8MHz를 만들어 준다. 이미 완성된 클럭이 들어오므로, 칩 안의 발진 회로를 건너뛴다는 뜻의 **BYPASS**를 고른다.

### ② 속도 올리고 나누기: Clock Configuration 탭

![8MHz 입력이 서보용 50Hz가 되기까지](images/05-clock.png)

윗줄이 이 탭에서 정하는 부분이다. **PLL**은 주파수를 올리는 회로다.

| 항목 | 값 | 계산 | 이유 |
|---|---|---|---|
| PLL Source | HSE | 8MHz | 외부 클럭 사용 |
| PLLM | 4 | 8 ÷ 4 = 2MHz | PLL에 넣기 전에 낮춤 |
| PLLN | 180 | 2 × 180 = 360MHz | 주파수 올리기 |
| PLLP | 2 | 360 ÷ 2 = 180MHz | F446의 최대 속도 |
| System Clock Mux | PLLCLK | 180MHz | PLL 결과를 CPU에 사용 |
| AHB Prescaler | 1 | 180MHz | CPU 쪽 버스 |
| APB1 Prescaler | 4 | 45MHz | APB1의 최대치 |
| APB2 Prescaler | 2 | 90MHz | APB2의 최대치 |

- **Prescaler**는 클럭을 나누는 값이다.
- **APB1, APB2**는 주변장치가 연결된 버스다. TIM4는 **APB1**에 있다.
- 버스 클럭을 1이 아닌 값으로 나누면 타이머에는 버스 클럭의 **2배**가 들어간다. 그래서 TIM4의 클럭은 45가 아니라 **90MHz**다. 화면의 `APB1 Timer clocks` 칸에서 확인한다.

서보만 돌린다면 180MHz까지 필요하지는 않다. 이 값은 나중에 라이다까지 함께 처리하려고 최대로 잡은 것이다. 클럭을 바꾸면 11장의 타이머 값도 다시 계산해야 한다.

> **핵심 정리**: 8MHz → PLL → 180MHz(CPU) → 45MHz(APB1) → 90MHz(TIM4)

**확인 문제**: PLLN을 90으로 바꾸면 CPU 클럭은 얼마가 될까? (계산만 해 본다)

<details><summary>답</summary>8 ÷ 4 × 90 ÷ 2 = 90MHz</details>

## 10. GPIO 설정

**GPIO**(General Purpose Input/Output)는 프로그램이 마음대로 쓸 수 있는 핀이다. 핀 하나는 여러 역할을 할 수 있으므로 하나를 골라 줘야 한다.

| 모드 | 뜻 | 이 프로젝트의 예 |
|---|---|---|
| **Input** | 핀의 전압을 읽는다 | (버튼은 아래 EXTI로 설정) |
| **Output** | CPU가 HIGH/LOW를 정한다 | PA5 (LED) |
| **EXTI** | 전압이 바뀌는 순간을 알아챈다 | PC13 (파란 버튼) |
| **Alternate Function** | 주변장치가 핀을 조종한다 | **PB6, PB7 (TIM4의 PWM)** |

**서보 핀은 Output이 아니라 Alternate Function(대체 기능)이다.** HIGH와 LOW를 CPU가 아니라 TIM4가 바꾸기 때문이다.

### 서보 핀 설정하기
1. Pinout & Configuration 탭의 칩 그림에서 **PB6**을 클릭하고 `TIM4_CH1`을 고른다.
2. **PB7**을 클릭하고 `TIM4_CH2`를 고른다.
3. 핀을 오른쪽 클릭해 **Enter User Label**에 `SERVO_L`, `SERVO_R`을 적는다. 이 이름이 코드의 `SERVO_L_Pin`이 된다.

타이머의 채널을 아직 켜지 않으면 핀이 노란색으로 보일 수 있다. 11장까지 마치면 초록색이 된다.

### 핀의 세부 값

| 항목 | 서보 핀 값 | 뜻 |
|---|---|---|
| Mode | Alternate Function Push Pull | 주변장치가 HIGH와 LOW를 모두 직접 밀어 준다 |
| Pull-up/Pull-down | No pull | 신호가 없을 때 약하게 당겨 둘지. 출력이 항상 정해지므로 필요 없다 |
| Maximum output speed | Low | 전압이 바뀌는 빠르기. 50Hz에는 Low로 충분하다 |
| User Label | SERVO_L / SERVO_R | 코드에서 쓸 이름 |

- **Push Pull**: HIGH일 때 3.3V 쪽으로, LOW일 때 GND 쪽으로 연결하는 출력 방식이다.
- **Pull-up/Pull-down**: 아무것도 연결되지 않은 입력이 제멋대로 흔들리지 않게 HIGH나 LOW 쪽으로 약하게 당기는 저항이다.

### LED 핀
PA5는 `GPIO_Output`, 이름은 `LD2`다. 보드 선택에서 NUCLEO-F446RE를 고르면 자동으로 설정된다. 시작할 때 값은 LOW(꺼짐)다.

> **핵심 정리**: 내가 직접 켜고 끄는 핀은 Output, 타이머가 다루는 핀은 Alternate Function.

**확인 문제**: PB6을 `GPIO_Output`으로 바꾸면 TIM4의 PWM이 핀으로 나올까?

<details><summary>답</summary>나오지 않는다. 핀이 TIM4와 연결되지 않고 CPU가 정한 HIGH나 LOW만 낸다.</details>

## 11. 타이머 설정

### CubeMX의 TIM4 화면

![CubeMX의 TIM4 설정 모식도](images/09-cubemx.png)

*실제 화면을 캡처한 것이 아니라 설정값을 보여 주려고 그린 모식도다.*

### ① Mode: 타이머를 어떻게 쓸지
**Timers > TIM4**에서 고른다.

| 항목 | 값 | 뜻 |
|---|---|---|
| Clock Source | Internal Clock | 9장에서 만든 90MHz를 센다 |
| Channel1 | PWM Generation CH1 | 채널 1로 PWM을 만든다 → PB6 |
| Channel2 | PWM Generation CH2 | 채널 2로 PWM을 만든다 → PB7 |

왜 TIM4일까? PB6과 PB7에 연결할 수 있는 타이머가 TIM4이기 때문이다. 핀마다 연결할 수 있는 주변장치가 정해져 있다.

### ② Parameter Settings: 숫자 정하기
목표는 **50Hz**(20ms마다 펄스 하나)다. RC 서보가 흔히 쓰는 주기다.

```
1단계: 1틱을 1µs로 만든다
  90,000,000 Hz ÷ (PSC + 1) = 1,000,000 Hz   →  PSC = 89

2단계: 20ms = 20,000µs마다 반복한다
  20,000틱 = ARR + 1                           →  ARR = 19999

3단계: 처음에는 정지 신호를 낸다
  1.5ms = 1500틱                               →  CCR = 1500
```

왜 1을 뺄까? 0부터 세기 때문이다. 0부터 19999까지는 모두 20000개다. 1틱을 1µs로 맞춘 덕분에 CCR에 µs 값을 그대로 쓸 수 있다.

| 항목 | 값 | 뜻 |
|---|---|---|
| Prescaler (PSC) | `89` | 90MHz를 90으로 나눠 1MHz |
| Counter Mode | Up | 0부터 위로 센다 |
| Counter Period (ARR) | `19999` | 20000틱마다 반복 |
| Internal Clock Division | No Division | 입력 신호 거르기용. PWM 주파수와 관계없다 |
| auto-reload preload | Disable | ARR을 바꾸면 바로 적용. 실행 중 ARR을 바꾸지 않으므로 상관없다 |
| Mode (채널마다) | PWM mode 1 | CNT가 CCR보다 작을 때 켜짐 |
| Pulse (채널마다) | `1500` | CCR의 시작값. 정지 신호 |
| Fast Mode | Disable | 특수한 빠른 반응 기능. 쓰지 않는다 |
| CH Polarity | High | "켜짐"을 HIGH로 낸다 |

**Pulse를 0이 아니라 1500으로 둔 이유**: PWM을 시작하자마자 정지 신호가 나가게 하려는 것이다.

### ③ 코드 만들기
**Project Manager**에서 Toolchain을 `STM32CubeIDE`로 두고 **GENERATE CODE**를 누른다. 지금까지 고른 값이 4부에서 볼 초기화 코드가 된다.

5V와 GND는 보드에 고정된 전원 핀이라 CubeMX에서 설정하지 않는다.

> **핵심 정리**: PSC로 1틱을 1µs로, ARR로 20ms 주기로, Pulse로 처음 신호를 정한다.

**확인 문제**: 1틱은 1µs로 두고 주기를 10ms로 바꾸려면 ARR은?

<details><summary>답</summary>10,000틱이므로 9999</details>

---

# 4부 코드

## 12. 코드의 구조

### 어떤 파일이 있나

| 파일 | 내용 | 누가 쓰나 |
|---|---|---|
| `Core/Startup/startup_stm32f446retx.s` | 전원을 켜면 가장 먼저 실행되는 코드 | 자동 생성 |
| `Core/Src/main.c` | 전체 순서와 **우리가 쓴 모터 코드** | 자동 생성 + 직접 작성 |
| `Core/Src/gpio.c` | 핀 초기화 | 자동 생성 |
| `Core/Src/tim.c` | 타이머 초기화 | 자동 생성 |
| `Core/Src/stm32f4xx_it.c` | 인터럽트 처리 | 자동 생성 |
| `Core/Inc/main.h` | 핀 이름 정의 | 자동 생성 |
| `Drivers/` | HAL 함수의 실제 내용 | ST 제공, 고치지 않음 |

직접 쓰는 코드는 **`USER CODE BEGIN`과 `USER CODE END` 사이에만** 넣는다. 그 밖에 쓴 내용은 CubeMX가 코드를 다시 만들 때 지워진다.

### 전원을 켜면 일어나는 일

![전원을 켠 뒤 실행되는 순서](images/15-boot.png)

시작 코드가 변수를 준비한 뒤 `main()`을 부른다. `main()`은 초기화를 한 번 하고, `while (1)` 안을 전원이 꺼질 때까지 반복한다. 아두이노의 `setup()`과 `loop()`에 해당한다.

### 가져오는 파일

<!-- src: Core/Src/main.c -->
```c
#include "main.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
```

| 줄 | 가져오는 것 |
|---|---|
| `main.h` | 핀 이름과 HAL 전체 |
| `dma.h` | DMA 초기화 함수. **DMA**는 CPU 대신 데이터를 옮기는 회로로, 라이다에 쓴다 |
| `tim.h` | `htim4`와 타이머 초기화 함수 |
| `usart.h` | 통신(USART) 초기화 함수. 라이다와 디버그용 |
| `gpio.h` | 핀 초기화 함수 |

### 핀 이름

<!-- src: Core/Inc/main.h -->
```c
#define SERVO_L_Pin GPIO_PIN_6
#define SERVO_L_GPIO_Port GPIOB
#define SERVO_R_Pin GPIO_PIN_7
#define SERVO_R_GPIO_Port GPIOB
```

<!-- src: Core/Inc/main.h -->
```c
#define LD2_Pin GPIO_PIN_5
#define LD2_GPIO_Port GPIOA
```

<!-- src: Core/Inc/main.h -->
```c
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
```

`SERVO_L`은 왼쪽 서보, `SERVO_R`은 오른쪽 서보, `LD2`는 초록 LED, `B1`은 보드의 파란 버튼이다.

나중에 24V 모터를 달 때 쓸 핀도 이름이 정해져 있다. 13장의 핀 초기화 코드에 나온다.

<!-- src: Core/Inc/main.h -->
```c
#define MOTOR_BIN1_Pin GPIO_PIN_10
#define MOTOR_BIN1_GPIO_Port GPIOB
#define MOTOR_STBY_Pin GPIO_PIN_7
#define MOTOR_STBY_GPIO_Port GPIOC
#define MOTOR_BIN2_Pin GPIO_PIN_8
#define MOTOR_BIN2_GPIO_Port GPIOA
```

<!-- src: Core/Inc/main.h -->
```c
#define MOTOR_AIN2_Pin GPIO_PIN_4
#define MOTOR_AIN2_GPIO_Port GPIOB
#define MOTOR_AIN1_Pin GPIO_PIN_5
#define MOTOR_AIN1_GPIO_Port GPIOB
```

CubeMX에서 적은 User Label이 이렇게 매크로가 된다. HAL은 핀을 "번호"와 "포트"로 나누어 받으므로 이름도 두 개씩 생긴다. 코드에 `GPIO_PIN_6` 대신 `SERVO_L_Pin`이 보이면 무엇에 쓰는 핀인지 바로 알 수 있다.

> **핵심 정리**: 초기화는 자동 생성, 동작은 `USER CODE` 구역에 직접 쓴다.

**확인 문제**: `MX_TIM4_Init()` 함수 안의 `19999`를 코드에서 직접 고치면 어떤 문제가 생길까?

<details><summary>답</summary>CubeMX에서 코드를 다시 만들면 .ioc의 값으로 되돌아간다. 설정은 .ioc에서 바꿔야 한다.</details>

## 13. 초기화 코드

`main()`의 앞부분이다. 이 장의 코드에서는 읽기 쉽게 **비어 있는 `USER CODE` 주석만 생략**했다. 생략하지 않은 `main.c`는 [부록 B](#부록-b-mainc-전체-코드)에 있다.

<!-- src: Core/Src/main.c -->
```c
int main(void)
{


  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();


  /* Configure the system clock */
  SystemClock_Config();


  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
```

| 코드 | 하는 일 |
|---|---|
| `HAL_Init()` | HAL을 준비하고 1ms마다 울리는 시계(SysTick)를 켠다 |
| `SystemClock_Config()` | 9장의 클럭 설정을 적용한다 |
| `MX_GPIO_Init()` | LED, 버튼, 예비 모터 핀을 설정한다 |
| `MX_DMA_Init()` | 라이다용. 서보와 관계없다 |
| `MX_USART1_UART_Init()` | 라이다 통신용. 서보와 관계없다 |
| `MX_USART2_UART_Init()` | PC로 글자를 보내는 용도. 지금은 쓰지 않는다 |
| `MX_TIM3_Init()` | 나중에 쓸 24V 모터용 PWM. 설정만 하고 시작하지 않는다 |
| `MX_TIM4_Init()` | **서보용 PWM을 설정한다** |

### 13-1. 클럭: `SystemClock_Config()`

<!-- src: Core/Src/main.c -->
```c
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}
```

위에서부터 네 단계다.

1. **전원 준비**: `__HAL_RCC_PWR_CLK_ENABLE()`은 전원 관리 회로를 켜고, `VOLTAGE_SCALE1`은 높은 속도에 맞게 칩 내부 전압을 올린다.
2. **클럭 만들기**: `RCC_OscInitStruct`라는 신청서에 9장의 값을 적고 `HAL_RCC_OscConfig()`에 낸다. `PLLQ`와 `PLLR`은 USB 같은 다른 회로용 출력이라 서보와 관계없다.
3. **Over-Drive**: 180MHz로 돌리려면 필요한 칩의 고속 모드다.
4. **클럭 나누기**: `RCC_ClkInitStruct`에 버스별 나누는 값을 적는다. `APB1CLKDivider = RCC_HCLK_DIV4`가 "÷4 = 45MHz"다.

`FLASH_LATENCY_5`는 Flash를 읽을 때 5박자를 기다리라는 뜻이다. CPU가 Flash보다 훨씬 빨라서, 기다리지 않으면 명령을 잘못 읽는다.

**`if (... != HAL_OK)`는 무엇일까?** HAL 함수는 성공하면 `HAL_OK`를 돌려준다. 다른 값이면 실패이므로 `Error_Handler()`를 불러 멈춘다. 초기화 코드 곳곳에 같은 모양이 나온다.

### 13-2. 핀: `MX_GPIO_Init()`

<!-- src: Core/Src/gpio.c -->
```c
void MX_GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|MOTOR_BIN2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, MOTOR_BIN1_Pin|MOTOR_AIN2_Pin|MOTOR_AIN1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MOTOR_STBY_GPIO_Port, MOTOR_STBY_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin MOTOR_BIN2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|MOTOR_BIN2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : MOTOR_BIN1_Pin MOTOR_AIN2_Pin MOTOR_AIN1_Pin */
  GPIO_InitStruct.Pin = MOTOR_BIN1_Pin|MOTOR_AIN2_Pin|MOTOR_AIN1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : MOTOR_STBY_Pin */
  GPIO_InitStruct.Pin = MOTOR_STBY_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(MOTOR_STBY_GPIO_Port, &GPIO_InitStruct);

}
```

세 가지 일이 반복된다.

1. **포트에 클럭 주기**: `__HAL_RCC_GPIOA_CLK_ENABLE()`. 클럭이 없으면 그 포트는 설정해도 움직이지 않는다.
2. **시작 값 정하기**: `HAL_GPIO_WritePin(포트, 핀, GPIO_PIN_RESET)`은 LOW를 낸다. 핀을 출력으로 바꾸기 전에 먼저 정해, 켜지는 순간 모터 핀이 HIGH로 튀지 않게 한다.
3. **신청서 쓰고 내기**: `GPIO_InitStruct`를 채워 `HAL_GPIO_Init()`에 낸다.

| 값 | 뜻 |
|---|---|
| `GPIO_MODE_OUTPUT_PP` | Push Pull 출력 |
| `GPIO_MODE_IT_FALLING` | HIGH에서 LOW로 떨어지는 순간을 감지 (버튼) |
| `GPIO_NOPULL` | 당김 저항 없음 |
| `GPIO_SPEED_FREQ_LOW` | 느린 출력 속도 |

`MOTOR_`로 시작하는 핀은 나중에 24V 모터를 달 때 쓸 예비 핀이다. 그런데 **서보 핀 PB6과 PB7은 여기에 없다.** 타이머가 쓰는 핀이라 13-4에서 따로 설정한다.

### 13-3. 타이머: `MX_TIM4_Init()`

<!-- src: Core/Src/tim.c -->
```c
void MX_TIM4_Init(void)
{


  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 89;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 19999;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 1500;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_TIM_MspPostInit(&htim4);

}
```

11장에서 고른 값이 그대로 들어 있다.

| 코드 | CubeMX 항목 |
|---|---|
| `htim4.Instance = TIM4` | 어느 타이머인지 |
| `Init.Prescaler = 89` | PSC |
| `Init.CounterMode = TIM_COUNTERMODE_UP` | 위로 세기 |
| `Init.Period = 19999` | ARR |
| `ClockSource = TIM_CLOCKSOURCE_INTERNAL` | Clock Source |
| `OCMode = TIM_OCMODE_PWM1` | PWM mode 1 |
| `Pulse = 1500` | CCR 시작값 |
| `OCPolarity = TIM_OCPOLARITY_HIGH` | 켜짐을 HIGH로 |

- **`htim4`**는 TIM4의 설정과 상태를 담는 구조체다. 이런 변수를 **핸들**(손잡이)이라고 한다. 이후 HAL 함수에 `&htim4`를 넘겨 "TIM4를 다뤄라"라고 알린다.
- 부르는 순서는 기본 설정(`HAL_TIM_Base_Init`) → 클럭 고르기(`HAL_TIM_ConfigClockSource`) → PWM 준비(`HAL_TIM_PWM_Init`) → 채널 1, 2 설정(`HAL_TIM_PWM_ConfigChannel`)이다.
- **`sMasterConfig`**는 타이머끼리 신호를 주고받는 기능이다. 쓰지 않는다는 설정이다.

`HAL_TIM_Base_Init()`은 안에서 `HAL_TIM_Base_MspInit()`을 불러 TIM4에 클럭을 준다.

<!-- src: Core/Src/tim.c -->
```c
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef* tim_baseHandle)
{
  // ... TIM3 부분 생략 ...
  else if(tim_baseHandle->Instance==TIM4)
  {
    /* TIM4 clock enable */
    __HAL_RCC_TIM4_CLK_ENABLE();
  }
}
```

타이머마다 이 함수를 함께 쓰므로, `else if`로 "넘겨받은 핸들이 TIM4이면"을 확인한다. `*`가 붙은 `tim_baseHandle`은 3장에서 본 포인터이고, 여기서는 `htim4`를 가리킨다.

### 13-4. 서보 핀을 타이머에 연결: `HAL_TIM_MspPostInit()`

`MX_TIM4_Init()`의 마지막 줄이 부르는 함수다.

<!-- src: Core/Src/tim.c -->
```c
void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  // ... TIM3 부분 생략 ...
  else if(timHandle->Instance==TIM4)
  {
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**TIM4 GPIO Configuration
    PB6     ------> TIM4_CH1
    PB7     ------> TIM4_CH2
    */
    GPIO_InitStruct.Pin = SERVO_L_Pin|SERVO_R_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM4;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  }
}
```

- `GPIO_MODE_AF_PP`: 10장에서 본 Alternate Function Push Pull이다. 핀의 조종권을 주변장치에 넘긴다.
- `GPIO_AF2_TIM4`: 넘겨받을 주변장치가 TIM4라는 뜻이다. 핀마다 연결 후보에 번호가 있고, PB6과 PB7에서는 TIM4가 2번이다.

이제 **TIM4 → PB6 → D10 → 서보**가 이어졌다. 하지만 아직 신호는 나오지 않는다.

> **핵심 정리**
> - 모든 초기화는 "클럭 켜기 → 신청서 채우기 → 함수에 내기"다.
> - 서보 핀은 `gpio.c`가 아니라 `tim.c`에서 설정한다.

**확인 문제**: `__HAL_RCC_TIM4_CLK_ENABLE()`이 없으면 어떻게 될까?

<details><summary>답</summary>TIM4에 클럭이 들어가지 않아 세지 못하고, PWM도 나오지 않는다.</details>

## 14. 모터를 돌리는 코드

`main()`의 뒷부분이다. 서보를 위해 직접 쓴 코드는 이것이 전부다.

<!-- src: Core/Src/main.c -->
```c
/* USER CODE BEGIN 2 */
HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);  /* SERVO_L PB6 */
HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);  /* SERVO_R PB7 */
/* USER CODE END 2 */

/* Infinite loop */
/* USER CODE BEGIN WHILE */
while (1)
{
  /* USER CODE END WHILE */

  /* USER CODE BEGIN 3 */
  /* 서보 시험: 정지 → 전진 → 정지 → 후진, 2초씩. 1500=정지, 멀수록 빠름 */
  static const uint16_t steps_us[] = {1500, 1700, 1500, 1300};
  for (uint32_t i = 0; i < sizeof steps_us / sizeof steps_us[0]; i++)
  {
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, steps_us[i]);
    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 3000 - steps_us[i]);  /* 우측은 거울 장착 */
    HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
    HAL_Delay(2000);
  }
}
/* USER CODE END 3 */
```

### 14-1. PWM 시작

`HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1)`이 채널 1의 출력을 켜고 타이머를 움직인다. `MX_TIM4_Init()`은 **설정만** 하므로 이 줄이 없으면 핀에서 아무것도 나오지 않는다. 가장 흔한 실수다. 두 줄은 각각 왼쪽(PB6)과 오른쪽(PB7)이다.

시작하는 순간 CCR은 1500이므로 정지 신호가 나온다.

### 14-2. 반복문 한 줄씩 읽기

**`static const uint16_t steps_us[] = {1500, 1700, 1500, 1300};`**
차례로 보낼 펄스 길이(µs)다. 정지, 전진, 정지, 후진이다. 최댓값이 1700이라 65,535까지 담는 `uint16_t`면 충분하다.

**`for (uint32_t i = 0; i < sizeof steps_us / sizeof steps_us[0]; i++)`**
배열의 값을 하나씩 꺼낸다. `sizeof`는 크기를 바이트로 알려 준다. 배열 전체 8바이트를 한 칸 2바이트로 나누면 4칸이다. 숫자 4를 직접 쓰지 않아서, 배열에 값을 더 넣어도 이 줄을 고칠 필요가 없다.

**`__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, steps_us[i]);`**
**속도를 바꾸는 핵심 줄이다.** 매크로이고, HAL 안에는 이렇게 정의돼 있다.

<!-- src: Drivers/STM32F4xx_HAL_Driver/Inc/stm32f4xx_hal_tim.h -->
```c
#define __HAL_TIM_SET_COMPARE(__HANDLE__, __CHANNEL__, __COMPARE__) \
  (((__CHANNEL__) == TIM_CHANNEL_1) ? ((__HANDLE__)->Instance->CCR1 = (__COMPARE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_2) ? ((__HANDLE__)->Instance->CCR2 = (__COMPARE__)) :\
   ((__CHANNEL__) == TIM_CHANNEL_3) ? ((__HANDLE__)->Instance->CCR3 = (__COMPARE__)) :\
   ((__HANDLE__)->Instance->CCR4 = (__COMPARE__)))
```

`조건 ? 참일 때 : 거짓일 때`는 짧게 쓴 조건문이다. 채널 1이면 CCR1에, 채널 2면 CCR2에 값을 쓴다. 우리 코드에서는 결국 이 한 줄이 된다.

```c
htim4.Instance->CCR1 = 1700;   // 2장에서 본 레지스터에 직접 쓰기
```

새 값은 다음 주기가 시작될 때 적용된다. 그래서 펄스가 중간에 잘리지 않는다.

**`__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 3000 - steps_us[i]);`**
오른쪽은 1500을 기준으로 뒤집은 값을 쓴다. 1700이면 1300, 1300이면 1700, 1500이면 그대로 1500이다. 좌우 바퀴는 거울처럼 마주 보고 달리므로, 양쪽에 같은 신호를 주면 차가 앞으로 가지 않고 제자리에서 돈다.

**`HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);`**
LED가 켜져 있으면 끄고, 꺼져 있으면 켠다. 코드가 돌고 있는지 눈으로 확인하는 용도다.

**`HAL_Delay(2000);`**
2000ms, 즉 2초를 기다린다. CPU는 이 줄에 머물지만 **TIM4는 계속 신호를 낸다.** 그래서 2초 동안 같은 속도로 돈다.

![8초 동안 양쪽 CCR과 LED의 변화](images/10-timeline.png)

네 단계가 끝나면 `while (1)` 때문에 처음으로 돌아간다. 한 바퀴는 8초다.

### 14-3. `HAL_Delay()`는 어떻게 시간을 알까

<!-- src: Core/Src/stm32f4xx_it.c -->
```c
void SysTick_Handler(void)
{
  HAL_IncTick();
}
```

**인터럽트**는 회로가 CPU를 불러 하던 일을 잠깐 멈추고 정해진 함수를 실행하게 하는 기능이다. SysTick이라는 시계가 1ms마다 CPU를 부르고, `HAL_IncTick()`이 숫자를 1씩 올린다. `HAL_Delay(2000)`은 이 숫자가 2000만큼 늘 때까지 기다린다.

### 14-4. 오류가 나면: `Error_Handler()`

<!-- src: Core/Src/main.c -->
```c
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
```

`__disable_irq()`로 인터럽트를 끄고 빈 `while (1)`에서 영원히 멈춘다. 초기화가 실패했는데 모터가 멋대로 도는 일을 막는다. 업로드했는데 LED가 전혀 바뀌지 않는다면 여기에 멈췄을 수 있다.

### 직접 바꿔 보기

| 하고 싶은 일 | 바꿀 곳 |
|---|---|
| 천천히 돌리기 | `{1500, 1600, 1500, 1400}` |
| 한 단계를 5초로 | `HAL_Delay(5000)` |
| 왼쪽 서보의 중립점 찾기 | `{1500}`으로 두고 1490, 1510 등으로 바꿔 보기 |

**중립점을 맞출 때 주의할 점**
- 오른쪽에는 `3000 - 값`이 들어가므로 반대로 움직인다. 배열을 1490으로 바꾸면 오른쪽은 1510이 된다.
- 두 서보의 중립점이 다르면 배열만 바꿔서는 둘 다 맞출 수 없다. 하나씩 찾은 뒤, 채널마다 따로 보정값을 더하도록 코드를 고쳐야 한다.
- CubeMX의 Pulse만 바꾸면 효과가 없다. 반복문이 시작하자마자 배열의 값으로 덮어쓴다.

> **핵심 정리**: 시작은 `HAL_TIM_PWM_Start()`, 속도는 `__HAL_TIM_SET_COMPARE()`, 유지 시간은 `HAL_Delay()`.

**확인 문제**: 배열을 `{1500, 1600, 1700, 1600}`으로 바꾸면 for문의 숫자도 고쳐야 할까?

<details><summary>답</summary>아니다. `sizeof`로 칸 수를 계산하므로 몇 칸이든 그대로 동작한다.</details>

## 15. 빌드와 업로드
**빌드**는 사람이 읽는 코드를 칩이 실행할 파일(`.elf`)로 바꾸는 일이고, **업로드**는 그 파일을 칩에 저장하는 일이다.

1. CubeIDE에서 **File > Import > Existing Projects into Workspace**로 이 프로젝트 폴더를 연다. 처음 한 번만 한다.
2. 서보를 고정하고 회전축 주변을 비운다. 처음에는 바퀴 없이 시험한다.
3. USB를 꽂고 서보의 외부 전원을 켠다.
4. 망치 아이콘으로 빌드한다. `0 errors`가 나와야 한다.
5. **Run > Run As > STM32 C/C++ Application**으로 올린다.

정상이면 LED가 2초마다 바뀌고, 업로드 약 2초 뒤에 첫 회전이 시작된다. 프로그램은 칩에 저장되므로 전원을 껐다 켜도 다시 실행된다.

터미널에서는 `bash tools/build.sh`로 빌드만 확인할 수 있다.

> **핵심 정리**: 빌드에서 `0 errors`를 확인하고, 업로드한 뒤에는 LED부터 본다.

**확인 문제**: USB를 뽑았다가 다시 꽂으면 프로그램을 다시 올려야 할까?

<details><summary>답</summary>아니다. 프로그램은 전원을 꺼도 남는 Flash에 저장돼 있다.</details>

---

# 5부 실전

## 16. 문제 해결

### 실제 사례: 회전할 때마다 보드가 꺼졌다
2026-12-28 시험에서 서보의 빨간 선을 Nucleo 5V에 꽂고 USB 허브로 전원을 줬다. PWM 값은 정상이었지만, 첫 회전이 시작될 무렵 USB 연결이 끊기고 보드가 다시 켜지는 일이 반복됐다.

![전류 부족으로 보드가 반복해서 꺼지는 과정](images/11-brownout.png)

가장 유력한 원인은 **서보가 출발할 때 쓰는 큰 전류**다. 전류를 직접 재거나 외부 전원으로 바꿔 확인한 것은 아니다.

### "디스크가 제대로 추출되지 않음" 알림이 뜨는 이유
Nucleo를 꽂으면 Mac은 보드를 **USB 디스크**로도 인식한다. Finder에 `NOD_F446RE`나 `UNDEFINED` 같은 이름으로 나타난다. 파일을 끌어다 놓아 프로그램을 올리게 하려고 ST-LINK가 제공하는 기능이다.

Mac은 디스크가 추출 절차 없이 사라지면 이 알림을 띄운다. 이런 때다.

| 상황 | 대처 |
|---|---|
| USB를 그냥 뽑았다 | 정상적인 알림이다. 싫으면 Finder에서 먼저 추출(⏏)한다 |
| **가만히 뒀는데 계속 뜬다** | 연결이 저절로 끊기고 있다. 전원 부족이나 케이블 접촉을 의심한다 |

위 사례에서는 Mac의 USB 기록에 3분 동안 70번 넘게 다시 연결된 것이 남았다. 디스크 고장이 아니라 **보드가 끊긴다는 신호**다. 이 디스크에 따로 저장한 파일이 없다면 잃을 것은 없다.

### 모터가 떨리는 이유
떨림은 한 가지 원인으로 생기지 않는다. LED(LD2)와 디스크 알림을 함께 보면 좁힐 수 있다.

| 함께 보이는 증상 | 의심할 원인 | 확인 방법 |
|---|---|---|
| 디스크 알림이 반복되거나 LED 박자가 깨짐 | 보드가 꺼졌다 켜짐 | 서보 빨간 선을 빼면 멈추는지 본다 |
| LED는 2초마다 정상, 회전할 때 떨림 | 서보 전압 부족 | 빨간 선을 외부 5~6V로 옮긴다 |
| 외부 전원인데도 떨림 | GND 미연결, 헐거운 선 | 세 선과 GND 공통 연결을 다시 꽂는다 |
| 정지 구간에서만 천천히 돌거나 움찔거림 | 중립점 오차 | [14장](#14-모터를-돌리는-코드)의 중립점 찾기를 따른다 |
| 2초마다 조금 움직이고 멈춤 | 각도형 서보 | 제품이 360도형인지 확인한다 |

위 사례에서는 연결이 안정된 뒤에도 보드 5V를 쓰는 동안 떨림이 남았다. 보드는 정상 신호를 내고 있었으므로 **서보 전압 부족**을 가장 먼저 의심한다. 서보가 전류를 많이 쓰면 전압이 떨어져 힘이 빠지고, 힘이 빠지면 전류가 줄어 전압이 돌아오는 일이 빠르게 반복되는 것으로 추정한다. 전압을 직접 재서 확인한 것은 아니다.

**해결 순서**
1. USB를 뽑고 서보의 빨간 선을 Nucleo 5V에서 뺀다.
2. [6장](#6-전원과-배선)처럼 외부 전원을 연결한다. GND는 함께 잇는다.
3. 다시 시험한다. 그래도 떨리면 접촉과 중립점을 본다.

### 증상별 확인
| 증상 | 먼저 볼 것 |
|---|---|
| Mac에서 보드가 안 보임 | 데이터 통신이 되는 USB 케이블인지, 전원 LED(LD3)가 켜졌는지 |
| 업로드 후 LED가 안 바뀜 | 보드가 F446RE인지. F401RE는 최대 84MHz라 이 펌웨어를 쓸 수 없다 |
| LED는 바뀌는데 서보가 안 움직임 | 서보 전원, GND 공통 연결, 신호선이 D10인지 |
| 회전할 때 보드가 꺼짐 | 서보 전원을 외부로 분리 |
| 정지 구간에서 천천히 돎 | 14장의 방법으로 중립점 찾기 |
| 조금 움직이고 멈춤 | 360도형이 아닌 각도형 서보인지 |

LED는 좋은 단서다. **LED가 바뀌면 코드는 돌고 있다는 뜻**이니 배선과 전원부터 보면 된다.

> **핵심 정리**
> - 디스크 알림이 저절로 반복되면 보드 연결이 끊기고 있는 것이다.
> - LED 박자가 정상인지 먼저 보고, 정상이면 서보 전원과 배선을 본다.
> - 서보 전원은 외부로 분리하고 GND는 함께 잇는다.

**확인 문제**: LED는 2초마다 정확히 바뀌고 디스크 알림도 없는데, 서보가 회전할 때만 떨린다. 무엇을 먼저 의심할까?

<details><summary>답</summary>서보로 가는 전압이나 전류가 부족한지 본다. LED가 정상이면 보드와 코드는 돌고 있다.</details>

## 17. 종합 연습 문제
1. CCR이 `1600`이면 펄스 길이와 듀티비는 얼마일까?
2. 전진과 후진을 지금보다 느리게 하려면 `steps_us`를 어떻게 바꿀까?
3. PSC를 그대로 두고 100Hz를 만들려면 ARR은 얼마일까?
4. 타이머 클럭이 84MHz인 보드에서 1틱을 1µs로 만들려면 PSC는 얼마일까?
5. 이 프로젝트의 TIM3은 PSC 0, ARR 4499다. 주파수는 얼마이고, 듀티비 30%를 만드는 CCR은 얼마일까?
6. LED는 2초마다 바뀌는데 서보가 전혀 움직이지 않는다. 무엇부터 확인할까?

<details>
<summary>답 보기</summary>

1. 1600µs = 1.6ms, 1600 ÷ 20000 = **8%**
2. 1500에 가깝게 바꾼다. 예: `{1500, 1600, 1500, 1400}`
3. 1,000,000 ÷ 100 = 10000이므로 ARR은 **9999**
4. 84,000,000 ÷ 1,000,000 = 84이므로 PSC는 **83**
5. 90,000,000 ÷ 4500 = **20kHz**, 4500 × 0.3 = **1350**
6. 코드는 돌고 있으므로 서보 전원, GND 공통 연결, D10 신호선 순서로 확인한다

</details>

---

# 부록

## 부록 A. 용어 사전

| 용어 | 뜻 |
|---|---|
| Alternate Function | 핀을 타이머 같은 주변장치가 조종하게 하는 모드 |
| APB1 / APB2 | 주변장치가 연결된 버스. TIM4는 APB1 |
| ARR | 타이머가 어디까지 세고 0으로 돌아갈지 정하는 값 |
| CCR | 출력을 바꿀 기준값. 서보에서는 펄스 길이 |
| CNT | 타이머가 지금까지 센 값 |
| CubeIDE | 코드를 쓰고, 빌드하고, 올리는 프로그램 |
| CubeMX | 핀과 클럭을 설정해 초기화 코드를 만드는 프로그램 |
| DMA | CPU 대신 데이터를 옮기는 회로 |
| Flash | 프로그램을 저장하는 기억 장치. 꺼도 남는다 |
| GND | 전압의 기준점이자 전류가 돌아가는 길 |
| GPIO | 프로그램으로 다루는 일반 핀 |
| HAL | ST가 제공하는 함수 모음 |
| HSE | 칩 밖에서 들어오는 빠른 클럭 |
| .ioc | CubeMX 설정 파일 |
| MCU | CPU, 기억 장치, 주변장치를 모은 칩 |
| PLL | 클럭 주파수를 올리는 회로 |
| PSC | 타이머에 들어온 클럭을 나누는 값 |
| PWM | 켜져 있는 시간을 조절하는 신호 방식 |
| RAM | 실행 중인 값을 두는 기억 장치. 끄면 사라진다 |
| RCC | 각 회로에 클럭을 나눠 주는 장치 |
| ST-LINK | 보드 위쪽의 업로드 회로 |
| SysTick | 1ms마다 CPU를 부르는 시계 |
| 주기 / 주파수 | 한 번 반복되는 시간 / 1초에 반복되는 횟수(Hz) |
| 듀티비 | 한 주기 중 켜져 있는 시간의 비율 |
| 드라이버 | 약한 신호로 모터의 큰 전류를 조절하는 회로 |
| 레지스터 | 회로의 동작을 정하는 기억 칸 |
| 매크로 | `#define`으로 이름을 붙인 값이나 코드 |
| 바이트 | 비트 8개 묶음 |
| 버스 | 칩 안에서 값을 주고받는 통로 |
| 비트 | 0이나 1을 담는 가장 작은 칸 |
| 빌드 | 코드를 칩이 실행할 파일로 바꾸는 일 |
| 인터럽트 | 회로가 CPU를 불러 정해진 함수를 실행시키는 기능 |
| 중립점 | 서보가 멈추는 펄스 길이. 보통 1500µs 근처 |
| 채널 | 타이머 하나에 있는 여러 출력 중 하나 |
| 클럭 | 회로가 맞춰 움직이는 박자 |
| 틱 | 타이머가 숫자를 하나 올리는 시간 |
| 펄스 | 잠깐 HIGH가 됐다가 LOW로 돌아오는 신호 |
| 핸들 | 주변장치의 설정과 상태를 담은 구조체. 예: `htim4` |

## 부록 B. main.c 전체 코드

`Core/Src/main.c`를 그대로 옮겼다. 처음에는 길어 보이지만 대부분 자동 생성된 주석이다. **`USER CODE BEGIN 2`부터 `USER CODE END 3`까지**가 직접 쓴 부분이다.

<!-- src: Core/Src/main.c -->
```c
/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);  /* SERVO_L PB6 */
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);  /* SERVO_R PB7 */
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    /* 서보 시험: 정지 → 전진 → 정지 → 후진, 2초씩. 1500=정지, 멀수록 빠름 */
    static const uint16_t steps_us[] = {1500, 1700, 1500, 1300};
    for (uint32_t i = 0; i < sizeof steps_us / sizeof steps_us[0]; i++)
    {
      __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, steps_us[i]);
      __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, 3000 - steps_us[i]);  /* 우측은 거울 장착 */
      HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
      HAL_Delay(2000);
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
```

맨 끝의 `assert_failed()`는 HAL 함수에 잘못된 값을 넘겼을 때 위치를 알려 주는 디버그용 함수다. `USE_FULL_ASSERT`를 정의하지 않았으므로 지금은 빌드에 들어가지 않는다.

## 부록 C. 설정값 한 장 요약

| 구분 | 항목 | 값 |
|---|---|---|
| 클럭 | 입력 / CPU / TIM4 | 8MHz / 180MHz / 90MHz |
| 핀 | 왼쪽 / 오른쪽 서보 | PB6 (D10) `TIM4_CH1` / PB7 (CN7-21) `TIM4_CH2` |
| 핀 모드 | 서보 / LED | Alternate Function Push Pull / Output |
| 타이머 | PSC / ARR | 89 / 19999 → 1틱 1µs, 주기 20ms |
| 신호 | 정지 / 전진 / 후진 | 1500 / 1700 / 1300 |
| 시작 | 함수 | `HAL_TIM_PWM_Start()` |
| 속도 변경 | 매크로 | `__HAL_TIM_SET_COMPARE()` |
| 전원 | 서보 1개 | 외부 5~6V, 3A 이상, GND 공통 |

**더 볼 자료**: 설정값의 근거는 [hardware-config.md](hardware-config.md), 원문 데이터시트는 [DataSheets/SOURCES.md](../DataSheets/SOURCES.md)에 있다.

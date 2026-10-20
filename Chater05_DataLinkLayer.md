# Socket Programming 
## YeoungNam University Computer Engineering Department

## Chapter 5: Data Link Layer
앞서 배운 OSI 7계층 모델에서 1계층부터 배워보려고 하였으나\
1계층의 경우 통신전공이 아니면 이해하기 어려운 부분이 많아 2계층부터 배우기로 하였습니다.\

## introduction
- 데이터링크 계층 개요
- 링크 사례 (1) PPP (Point to Point Protocol)
- 링크 사례 (2) 이더넷 (Ethernet)
- 링크 사례 (3) 무선랜 (Wireless LAN, WI-FI)
- 이더넷 스위치
- 가상랜 (VLAN, Virtual LAN)

## 데이터링크 계층 개요
- 목표 : '데이터 덩어리'를 한 링크 너머의 노드까지 '믿음직스럽게' 전달하는 것
- 핵심기능 4가지
    - 캡슐화 (Framing) : 상위계층에서 받은 데이터를 프레임 단위로 나누어 전송 \
      데이터 덩어리를 전송에 적합한 형태인 패킷(Frame)으로 변환.
    - 오류제어 (Error Control) : 전송 중 발생할 수 있는 오류를 검출하고 재전송 요청 \
      인간이 개입할 수 없는 오류도 존재하므로 이 오류를 파악하고 수정한다.
    - 흐름제어 (Flow Control) : 송신측이 수신측보다 빠르게 데이터를 보내는 것을 방지 \
      수신측이 처리할 수 있는 속도보다 송신측이 빠르게 데이터를 보내는 것을 방지하여 데이터 손실을 막는다.
    - 다중접속제어 (Multiple Access Control) : 여러 노드가 하나의 링크를 공유할 때 충돌을 방지
      공유 링크에서 여러 노드가 동시에 데이터를 전송할 경우 충돌이 발생할 수 있으므로 이를 방지하는 방법을 제공한다.

## 링크 사례 (1) PPP (Point to Point Protocol)
- WAN(Wide Area Network)에서 사용되는 프로토콜 \
라우터 사이를 연결하는 장거리 링크(혹은 네트워크) 
    - WAN Encapsulation Protocols
        - Leased Line Protocol (LLP) : 전용선으로 연결된 두 노드 사이에서 사용되는 프로토콜
        - Circuit Emulation Service (CES) : 전화망을 통해서 데이터를 전송할 수 있도록 하는 프로토콜
        - Packet-switched Protocol (PSP) : 패킷 스위칭 네트워크에서 데이터를 전송할 수 있도록 하는 프로토콜
    - 네트워크의 물리적 사이즈
        - LAN(Local Area Network) : 1km 이내
        - MAN(Metropolitan Area Network) : 1~100km
        - WAN(Wide Area Network) : 100km 이상

- PPP (Point to Point Protocol)
    - PPP는 WAN에서 사용되는 데이터링크 계층 프로토콜로, 두 노드 간의 직접 연결을 통해 데이터를 전송하는 데 사용됩니다.\
    두 노드간의 연결이라고 해도 링크 내 여러 선이 존재해서 각각의 선을 사용해서 데이터를 전송할 수 있습니다.\
    하지만 half-duplex 방식의 경우 프레임 충돌이 발생할 수 있다. PPP는 full-duplex 방식으로 동작하여 충돌을 방지합니다.

### (1) PPP 프레임 구조 : 캡슐화(Encapsulation)
- PPP 프레임 구조는 다음과 같이 구성됩니다.
| Byte  | 1    | 1       | 1       | 1 or 2   | Variable    | 2   | 1    |
| ----- | ---- | ------- | ------- | -------- | ----------- | --- | ---- |
| Field | Flag | Address | Control | Protocol | Payload | Checksum | Flag |

    [헤더]
- **Flag : 프레임의 시작과 끝을 나타내는 0x7E 값**
- Address : 목적지 주소를 나타내는 0xFF 값
- Control : 제어 정보를 나타내는 0x03 값
- **Protocol : 상위 계층의 프로토콜을 나타내는 값** 

    [페이로드]
- Payload : 실제 데이터를 포함하는 부분 

    [트레일러]
- Checksum : 데이터의 무결성을 검사하는 데 사용되는 값
- Flag : 프레임의 시작과 끝을 나타내는 0x7E 값

```
흐름도 

A ----> B
       1) Flag 확인해서 PPP 프레임인지 확인
       2) Address 확인해서 목적지 주소인지 확인 (OFF) : 굳이 점대점통신에서는 필요없음
       3) Control 확인해서 제어 정보인지 확인 
       4) Protocol 확인해서 상위 계층의 프로토콜인지 확인 : 2계층에서 확인 후 3계층으로 전달
```

**프레임의 시작과 끝을 표시해주는 Flag 필드가 존재한다(PPP통신의 핵심)**
- PPP Flag 필드의 값은 0x7E로, 이 값이 프레임의 시작과 끝을 나타냅니다.\
- Q : 만약 전송 중에 0x7E 값이 데이터에 포함되어 있다면 어떻게 될까?\
- A : Byte Stuffing 기법을 사용해서 데이터에 포함된 0x7E 값을 다른 값으로 변환하여 전송합니다.
```

송신자 : Frame에 0x7E 값이 포함되어 있으면 0x7D, 0x5E로 변환하여 전송
         Frame에 0x7D 값이 포함되어 있으면 0x7D, 0x5D로 변환하여 전송
수신자 : Frame을 수신한 후 0x7D, 0x5E를 0x7E로 변환하여 원래 데이터로 복원
         Frame을 수신한 후 0x7D, 0x5D를 0x7D로 변환하여 원래 데이터로 복원
```

### (2) PPP 오류제어 : 오류검출(Error Detection)
CRC(Cyclic Redundancy Check) : 데이터의 무결성을 검사하는 데 사용되는 오류 검출 기법 \
PPP에서는 CRC로 오류를 감지하지만 수정은 하지않고 오류가 발생한 Frame은 버린다.

또한 PPP는 Flow Control 기능을 제공하지 않기 떄문에 수신자가 느릴 경우 수신 버퍼가 넘칠 수 있다.

만약 오류제어나 흐름 제어가 필요하다면 PPP Protocol 위에 IEEE 802.2 LLC(Logical Link Control) 프로토콜을 사용하여 오류제어나 흐름제어를 구현할 수 있다.\
하지만 실제로 추가적인 오류제어나 흐름제어를 구현하는 경우는 거의 없다.

### (3) PPP의 부가기능
- PPP는 IP 주소전달, 인증 등 다른 데이터링크계층 프로토콜이 잘 제공하지 않는 부가기능을 제공한다.

## 링크 사례 (2) 이더넷 (Ethernet)
이더넷은 공유링크 방식의 LAN에서 사용하는 데이터링크 계층 프로토콜 중 하나이다.\
물리계층 과 데이터링크계층을 모두 포함하는 프로토콜로, LAN에서 가장 널리 사용되는 프로토콜이다.\
여태 수많은 Access Link Method가 존재했지만, 이더넷이 가장 널리 사용되는 이유는 다음과 같다.
- 단순함(따라서 저렴함)
- 전송 속도가 빠르다
- 이미 시장을 선점하였다. (수요가 많다)

이더넷은 Standard Ethernet(10Mbps), Fast Ethernet(100Mbps), Gigabit Ethernet(1Gbps), 10 Gigabit Ethernet(10Gbps) 등 다양한 속도로 발전해왔다.\
또한 각 데이터링크 계층 프로토콜은 다양한 물리계층 프로토콜과 결합하여 사용될 수 있다.\

ex) Standard Ethernet은 10Base-T, 10Base-2, 10Base-5 등 다양한 물리계층 프로토콜과 결합하여 사용될 수 있다.

### (1) 이더넷 프레임 구조 : 캡슐화(Encapsulation)
이더넷 프레임은 다음과 같이 구성됩니다. (DIX Ethernet or Ethernet II)
| Byte | 8 | 6   | 6   | 2   | 46 ~ 1500 | 4   |
| ---- | ----- | ------ | ------ | ----------- | --- |
| Field | Preamble | Destination Address | Source Address | Type | Payload | CRC |

[헤더]
- **Preamble : 프레임의 시작을 알리는 8바이트의 패턴 (10101010)** \
  사전에 미리 약속된 패턴으로, 수신측이 프레임의 시작을 인식할 수 있도록 도와줍니다.
- Destination Address : 목적지 MAC 주소를 나타내는 6바이트의 값
- Source Address : 송신자 MAC 주소를 나타내는 6바이트의 값 \
  Destination Address와 Source Address는 공유링크에서 충돌을 방지하기 위해 사용됩니다.
- **Type : 상위 계층의 프로토콜을 나타내는 2바이트의 값** \
  3계층에서 어떤 프로토콜을 사용하여 데이터를 처리해야 하는지 결정하는 데 사용됩니다.

[페이로드]
- Payload : 실제 데이터를 포함하는 부분 (46 ~ 1500바이트) \
  이더넷의 경우 최소, 최대 바이트가 정해져 있다. 또한 최대 크기가 압도적으로 크기 때문에 대부분의 경우 Payload는 1500바이트로 전송된다.

[트레일러]
- FCS(Framing Check Sequence) : 데이터의 무결성을 검사하는 데 사용되는 4바이트의 값 (CRC) \
  하지만 이 끝이 상당히 모호하다, 신호가 사라지는 형식으로 끝을 알린다. 

추가로 다른 방식의 이더넷 프레임 구조도 존재한다. (IEEE 802.3 Ethernet)
| Byte | 7   | 1   | 6   | 6   | 2   | 46 ~ 1500 | 4   |
| ---- | --- | --- | --- | --- | --- | --------- | --- |
| Field | Preamble | SFD | Destination Address | Source Address | Length | Payload | CRC |

이렇게 바꾼 이유는 IEEE 802.3에서 Type 필드 대신 Length 필드를 사용하여 Payload의 길이를 나타내기 위해서이다.\
하지만 실제로는 Type 필드를 사용하는 DIX Ethernet이 더 널리 사용된다.\

*Q : Ethernet 2 프레임과 IEEE 802.3 프레임을 구별할 수 있을까?*
A : 동일한 링크에서 두 프레임이 혼재되어 사용되어도 구별할 수 있다.\
Ethernet 2 프레임의 최대 길이는 1526byte인데 type 필드의 값이 1536byte 이상이기 떄문에 구별가능하다.

Ethernet 2와 IEEE 802.3 프로토콜의 스택을 비교하면 다음과 같다.
| Ethernet 2  | IEEE 802.3                 |
| ----------- | -------------------------- |
| Application | Application                |
| Transport   | Transport                  |
| Network     | Network                    |
|             | LLC (Logical Link Control) |
| MAC         | MAC                        |
| Physical    | Physical                   |

위 상황 처럼 IEEE 802.3은 MAC 계층과 LLC 계층으로 나뉘어져 있다.\
유선 연결 상황에서는 에러가 잘 안나기 떄문에 LLC 계층을 사용하지 않고 Error Control을 하지 않는 방식을 더 선호한다. 

### (2) 이더넷 오류제어 : 오류검출(Error Detection)
CRC에 의해서 오류가 발생하면 검출하지만 수정은 하지않고 오류가 발생한 Frame은 버린다.\
만약 버리는게 싫다면 IEEE 802.2 LLC(Logical Link Control) 프로토콜을 사용하여 오류제어나 흐름제어를 구현할 수 있다.\

초기 이더넷에는 흐름제어 기능이 없었지만 1997년 IEEE 802.3x 표준에서 흐름제어 기능이 추가되었다.\
- Pause Frame : 수신측이 송신측에게 일시적으로 전송을 중단하도록 요청하는 프레임 \
  Pause Frame은 2계층에서 동작하며, 수신측이 처리할 수 있는 속도보다 송신측이 빠르게 데이터를 보내는 것을 방지하여 데이터 손실을 막는다.

### (3) 이더넷의 다중접속제어 : CSMA/CD (Carrier Sense Multiple Access with Collision Detection)
PPP와 달리 이더넷은 공유링크 방식이기 때문에 다중접속제어(MAC, Multiple Access Control) 기능이 필요하다.\
수많은 방법 중 CSMA/CD (Carrier Sense Multiple Access with Collision Detection) 방식이 가장 널리 사용된다.\

- CSMA (Carrier Sense Multiple Access) : 충돌을 감지하기 전에 먼저 채널을 감지하여 전송을 시도하는 방식\
  말하기 전에 일단 듣고, 채널이 비어있으면 전송을 시도한다.\
  하지만 완벽하게 충돌을 피할 수 없다.
- CD (Collision Detection) : 충돌이 발생하면 전송을 중단하고 일정 시간 후 재전송을 시도하는 방식\
  송신자는 프레을 전송하면서 지속적으로 충돌여부를 감지한다. 충돌이 발생하면 전송을 중단하고 일정 시간 후 재전송을 시도한다.

1) CSMA에서 충돌이 발생하는 경우 (1)
다음과 같은 상황을 가정해보자.\
A와 B가 같은 공유링크를 사용하고 있으며, 멀리 떨어져 있어 서로의 전송 간 딜레이가 존재한다. (Propagation Delay) \
둘이 CSMA에 따라서 채널을 감지하고 전송을 시도한다고 가정하자.\
```
HOST A : 채널 감지 -> 채널 비어있음 -> 전송 시작
HOST B : 채널 감지 -> 채널 비어있음 -> 전송 시작

1) HOST A가 전송을 시작한 후, HOST B가 채널을 감지했을 때, HOST A의 전송 신호가 아직 HOST B에게 도달하지 않았기 때문에, HOST B는 채널이 비어있다고 판단하고 전송을 시작합니다.\
2) 이로 인해 두 호스트가 동시에 전송을 시작하게 되어 충돌이 발생합니다.\

이는 CSMA의 한계로, 채널 감지만으로는 충돌을 완전히 방지할 수 없음을 보여줍니다.
하지만 여기서 만약 충돌을 감지하였음에도 링크를 계속 전송한다면 오류가 발생한 채로 또 기다려야하는 대기시간이 발생합니다. 
우리는 이 시간을 줄이기 위해서 CD(Collision Detection) 방식을 사용합니다.\
```

2) CSMA/CD에서 충돌이 발생하는 경우 (2)
A) 1-persistent CSMA/CD
```
     |||||||||||||||||||||||| : Continuously Sense
---(         BUSY           )---
```
현재 프레임의 전송 완료를 지속적으로 감지하면서 , 채널이 비어있으면 즉시 전송을 시작합니다.\
하지만 이러한 방식은 나말고 또다른 호스트가 채널이 비어있다고 판단하여 전송을 시작할 수 있기 때문에 충돌이 발생할 수 있습니다.\
하지만 이더넷은 CSMA방식으로 위 1-Persistent CSMA 방식을 사용하며 충돌이 발생하면 CD(Collision Detection) 방식을 사용하여 충돌을 감지하고, 일정 시간 후 재전송을 시도합니다.
B) 0-persistent CSMA/CD
```
     |Sense (WAIT) |Sense (WAIT)      |Sense&Transmit
---(         BUSY           )---
```
처음에 채널이 바쁘면, 채널이 비어있을 때까지 랜덤하게 기다리고 다시 체크합니다.\
이후 채널이 비어있으면 즉시 전송을 시작합니다.\
C) P-persistent CSMA/CD \
이건 넘어가겠습니다. 

**충돌해소** : 충돌을 감지한 송신자가 일단 전송을 멈추었다가 다시 전송을 시도할때 어떤 문제가 발생할 수 있는가?\
같이 충돌을 감지한 송신자들이 동시에 전송을 시도하면 또다시 충돌이 발생할 수 있다.\
따라서 충돌한 노드들 중 단 하나만 다시 전송을 시도하도록 프로토콜을 설계해야한다. \
아래는 이와 관련한 방법이다. 

- 랜덤 백오프(Random Backoff) : 충돌이 발생한 노드들이 일정 시간 동안 랜덤하게 기다린 후 다시 전송을 시도하도록 하는 방법\
  충돌이 발생하면, 각 송신자는 일정 시간 동안 랜덤하게 기다린 후 다시 전송을 시도합니다.\
  이렇게 하면 동시에 전송을 시도하는 노드가 줄어들어 충돌 가능성이 낮아집니다.\
  보다 정확히는 Truncated Exponential Backoff 알고리즘을 사용하여 충돌 횟수가 증가할수록 대기 시간을 지수적으로 증가시킵니다.\

- CSMA/CD 알고리즘의 동작 과정
```
1. Backlogged frame?    - Yes: Wait for a random backoff time
   - No: Sense the channel
2. Channel idle?        - Yes: Transmit the frame
   - No: Wait until the channel is idle
3. Send a frame
4. Collision detected? - Yes: Stop transmitting, send a jam signal, and go to next step
   - No: Frame transmitted successfully
5. Wait for a random backoff time and go to step 1
```
### 기타 
*Q : 이더넷 프레임의 최소크기의 존재이유는?
A : 이더넷에서 충돌을 감지하기 위해서는 프레임이 전송되는 동안 충돌이 발생했는지 확인할 수 있어야 합니다.\
하지만 만약 프레임이 너무 짧으면, 송신자는 프레임이 다 전송되고 난 후에 충돌이 발생했는지 확인할 수 있게된다.\
따라서 최대링크 길이와 최소프레임 크기를 정하여 충돌을 감지할 수 있도록 한다.\


**MAC 주소** : LAN에서 각 노드를 구별하기 위해 사용되는 고유한 식별자.\
이더넷은 공유링크방식이기 때문에, 각 노드가 서로를 구별할 수 있어야 한다.\
MAC (Media Access Control) 주소는 48비트(6바이트)로 구성되며, 일반적으로 16진수로 표현됩니다.\
처음 24비트는 제조사 식별자(OUI, Organizationally Unique Identifier)로 사용되고, 나머지 24비트는 제조사가 할당한 고유한 식별자로 사용됩니다.\
사실 MAC 주소는 한 링크에서만 고유하면 충분하나 , 제조사에서 전세계적으로 고유하게 할당하여 충돌을 방지합니다.

## 링크 사례 (3) 무선랜 (Wireless LAN, WI-FI)
이더넷의 무선버전이 되길 바라며 IEEE 802.11 표준으로 개발되었다.\
원래 이름이 WI-FI가 아니라 IEEE 802.11이었으나, WI-FI Alliance라는 단체에서 마케팅을 위해 WI-FI라는 이름을 붙였다.

### 전형적인 구성
원래 초기의 AP를 주력으로 하지 않고 ADD-ONE 방식으로 무선랜을 구성했으나, 현재는 AP를 중심으로 구성하는 방식이 일반적이다.\

**AP(Access Point)** : 무선랜에서 클라이언트 장치들이 연결되는 중심 장치.\
동일 AP에 있는 STA(Station)들은 이를 통해 라우터와 통신도 가능하지만, 서로 직접 통신도 가능하다.\

**STA(Station)** : 무선랜에 연결된 클라이언트 장치.\
얘들은 인증(Authentication)과 연결(Association)을 통해 AP에 연결된다.\

처음 STA가 AP 연결되기 위해서 아래와 같은 절차를 거친다.
1. STA는 AP를 찾기 위해 스캔(Scan) 과정을 수행합니다.
2. 적절한 AP를 찾으면, STA는 AP에 연결 요청을 보내고, AP는 이를 수락합니다.
3. 연결이 완료되면, STA는 AP를 통해 네트워크에 접속할 수 있습니다.
4. 연결 신호가 약해지면 STA는 다시 스캔 과정을 수행합니다.
5. 이후 다시 적절한 AP를 찾아 연결을 시도합니다.

### WIFI의 프레임 구조 : 캡슐화 (Capsulation)
| Byte | 2   | 2   | 6   | 6   | 6   | 2   | 6   | Variable | 4   |
| ---- | --- | --- | --- | --- | --- | --- | --- | -------- | --- |
| Field | Frame Control | Duration | Address 1 | Address 2 | Address 3 | Sequence Control | Address 4 | Payload | FCS |

구체적으로 알 필요는 없지만 두가지는 알아두자.\
- 헤더 필드가 다른것들에 비해서 가장 길다. 
- Checksome (FCS) 필드가 있어서 오류를 검출하고 수정할 수 있다.

### WIFI의 오류제어 : 오류검출 및 수정 (Error Detection and Correction)
32비트 (4바이트) 의 CRC(Cyclic Redundancy Check) 필드를 사용하여 오류를 검출하고, 필요에 따라 오류를 수정할 수 있다.\
오류 정정 방법은 Stop and wait ARQ(Automatic Repeat reQuest) 방식을 주로 사용한다. 3가지 정도의 다른 ARQ 방식이 존재한다.\
```
Host A ----> Host B
       1) Host A가 Frame을 전송
       2) Host B가 Frame을 수신하고, 오류를 검출
       3) 오류가 없으면, Host B는 ACK(Acknowledgment) 신호를 Host A에게 전송
       4) 오류가 있으면, Host B는 NACK(Negative Acknowledgment) 신호를 Host A에게 전송
       5) Host A는 ACK를 받으면 다음 Frame을 전송, NACK를 받으면 해당 Frame을 재전송
```
위 방법을 통해서 흐름 제어(Flow Control)도 가능하다.\

### WIFI의 흐름제어 (Flow Control)
WIFI는 명시적인 Flow Control 기능은 없지만 , Stop and wait ARQ 방식을 통해 흐름 제어를 구현할 수 있다.\
Stop and wait ARQ 방식은 수신자가 ACK 신호를 회신해야 송신자가 다음 프레임을 보낼 수 있으므로 부분적인 흐름 제어효과를 얻을 수 있다.

### WIFI의 다중접속제어 : CSMA/CA (Carrier Sense Multiple Access with Collision Avoidance)
WIFI는 이더넷의 무선버전을 목표로 개발되었으므로, 이더넷에서 사용되는 CSMA/CD 방식을 그대로 적용하고자 하였으나 \
아래와 같은 이유로 인해 CSMA/CD 방식을 사용할 수 없었다.


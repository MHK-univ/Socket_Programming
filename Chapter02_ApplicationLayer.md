<!--
  원본: Kyle(김민호)이 먼저 작성
  수정: Claude가 이후 오타·사실관계를 바로잡고 구조를 정리함 (2026-12-09)

  [주요 수정 사항]
  - 오탈자: 전 서계 → 전 세계 / 왭 → 웹 / 하므로써 → 함으로써 / Headerfield → Request line(헤더) 표현 정리
  - HTTP는 2계층이 아니라 **응용 계층(7계층)** 프로토콜이므로 수정
  - IP Broadcast 표기: xxxxxxxx.xxxxxxxx.x.11111111 → xxxxxxxx.xxxxxxxx.xxxxxxxx.11111111
  - 255.255.255.255는 "Subnet Broadcast"가 아니라 "Limited Broadcast(현재 서브넷 방송)"으로 구분
  - DHCP ACK의 dest 표기에 빠진 쉼표 보충
  - HTTP 1.1의 성능 개선: Multiplexing은 HTTP/2의 기능이므로 분리하고, 중복되어 있던 설명을 정리
  - 그 외 [Claude 보충]으로 표시된 부분은 Claude가 덧붙인 설명
-->

# Socket Programming
## 영남대학교 컴퓨터공학과

# Chapter 2: Application Layer
응용계층은 사용자와 직접적으로 상호작용하는 계층으로, 사용자가 원하는 서비스를 제공한다.

# DNS(Domain Name System)
사람은 용도에 따른 식별자를 각 개인마다 소유하고 있다. (예 : 이름, 전화번호, 주민등록번호 등)
그렇다면 HOST는 어떨까? HOST는 IP 주소라는 식별자를 가지고 있다.
그럼 이 IP 주소를 사람들이 항상 외우고 다녀야 할까? 그건 아니다. 도메인이라는 이름을 대신 사용하면 된다! (예 : www.naver.com, www.google.com 등) 하지만 도메인으로 호스트에 접속하기 위해선 도메인과 IP 주소를 매핑하는 시스템이 필요하다. 이 시스템이 바로 DNS이다.

## DNS와 ARP의 차이점
ARP는 IP 주소와 MAC 주소를 매핑하고 범위는 하나의 공유 링크로 제한된다.
DNS는 도메인과 IP 주소를 매핑하고 범위는 인터넷 전체로 제한이 없다.

## 분산, 계층식 DNS
DNS는 분산, 계층식 구조를 가지고 있다.
```
    Root DNS Server (전 세계 약 13개의 Root DNS Server 존재)
        |
    Top Level Domain DNS Server (com, net, org, kr 등)
        |
    Authoritative DNS Server (각 도메인별 DNS Server)
        |
    Local DNS Server (ISP에서 제공하는 DNS Server)
```
> [Claude 보충] Local DNS Server는 엄밀히는 계층 구조의 일부가 아니라, 호스트의 질의를 대신 처리해 주는 "대리인"이다. (그래서 호스트는 Local DNS Server에게만 요청한다.)

## DNS의 동작
영남대학교에서 www.amazon.com에 접속하고자 한다면 아래와 같은 두 가지 방법 중 하나로 접속이 가능하다.

## Iterative Query
1) HOST는 영남대학교 Local DNS Server에 www.amazon.com의 IP 주소를 요청한다.
2) Local DNS Server는 Root DNS Server에 www.amazon.com의 IP 주소를 요청한다.
3) Root DNS Server는 Local DNS Server에게 Top Level Domain DNS Server의 IP 주소를 알려준다.
4) Local DNS Server는 Top Level Domain DNS Server에 www.amazon.com의 IP 주소를 요청한다.
5) Top Level Domain DNS Server는 Local DNS Server에게 Authoritative DNS Server의 IP 주소를 알려준다.
6) Local DNS Server는 Authoritative DNS Server에 www.amazon.com의 IP 주소를 요청한다.
7) Authoritative DNS Server는 Local DNS Server에게 www.amazon.com의 IP 주소를 알려준다.

최종적으로 Local DNS Server에게 Authoritative DNS Server가 www.amazon.com의 IP 주소를 알려준다.

## Recursive Query
1) HOST는 영남대학교 Local DNS Server에 www.amazon.com의 IP 주소를 요청한다.
2) Local DNS Server는 Root DNS Server에 www.amazon.com의 IP 주소를 요청한다.
3) Root DNS Server는 Top Level Domain DNS Server에 www.amazon.com의 IP 주소를 요청한다.
4) Top Level Domain DNS Server는 Authoritative DNS Server에 www.amazon.com의 IP 주소를 요청한다.
5) Authoritative DNS Server는 Top Level Domain DNS Server에게 www.amazon.com의 IP 주소를 알려준다.
6) Top Level Domain DNS Server는 Root DNS Server에게 www.amazon.com의 IP 주소를 알려준다.
7) Root DNS Server는 Local DNS Server에게 www.amazon.com의 IP 주소를 알려준다.

최종적으로 Local DNS Server에게 Root DNS Server가 www.amazon.com의 IP 주소를 알려준다.

> [Claude 보충] 시험에서는 서버 이름만 순서대로 적는 형태로 나온다. 예) Iterative: `S1→Root→S1, S1→TLD→S1, S1→Authoritative→S1`, Recursive: `S1→Root→TLD→Authoritative→TLD→Root→S1`

# DHCP(Dynamic Host Configuration Protocol)
DHCP는 IP 주소를 자동으로 할당해주는 프로토콜이다.
응용계층에 있는 Protocol 중 굉장히 중요한 Protocol이다.

호스트가 인터넷에 연결될 때 동적으로 IP 주소를 얻을 수 있도록 한다.
필요한 순간에만 IP 주소를 할당함으로써 IP 주소를 재활용 가능하게 하고, 모바일 사용자도 지원해준다.

## DHCP 동작
1) 호스트는 "DHCP Discover" 메시지를 브로드캐스트로 전송한다.
2) DHCP 서버는 "DHCP Offer" 메시지를 호스트에게 전송한다.
3) 호스트는 "DHCP Request" 메시지를 DHCP 서버에게 전송한다.
4) DHCP 서버는 "DHCP ACK" 메시지를 호스트에게 전송한다.

### IP Broadcast
인터넷은 인터넷 전체로 Broadcast를 보내는 것은 지원하지 않는다. 하지만 특정 Subnet에 대해서는 Broadcast를 지원한다.
ex) xxxxxxxx.xxxxxxxx.xxxxxxxx.11111111 (HOST ID가 모두 1) : Subnet Broadcast

만약 HOST가 속해 있는 서브넷에 Broadcast를 보내고자 하지만 자신이 속한 서브넷의 주소를 모른다면 위의 예시는 다음과 같이 변경된다.
ex) 11111111.11111111.11111111.11111111 (255.255.255.255) : Limited Broadcast (현재 서브넷)
이는 인터넷 전체로 보내는 Broadcast를 뜻하는 것이 아님에 유의하자.

## DHCP 동작 (계속)
```
    Client
        DHCP Discover (브로드캐스트)
        [ src : 0.0.0.0, 68,            (DHCP Client Port는 이미 68로 정해져있다.)
          dest : 255.255.255.255, 67    (DHCP Server Port는 이미 67로 정해져있다.)
          yiaddr : 0.0.0.0
          transaction ID : 654 ]

    Server
        DHCP Offer (브로드캐스트)
        [ src : 165.229.1.10, 67,
          dest : 255.255.255.255, 68
          yiaddr : 165.229.1.4
          transaction ID : 654
          TTL : 3600 ]

    Client
        DHCP Request (브로드캐스트)
        [ src : 0.0.0.0, 68,
          dest : 255.255.255.255, 67   (이미 DHCP 서버의 IP를 알고 있지만 DHCP 서버가 여러 개일 수 있으므로 브로드캐스트로 요청한다.)
          yiaddr : 165.229.1.4
          transaction ID : 655
          TTL : 3600 ]

    Server
        DHCP ACK (브로드캐스트)
        [ src : 165.229.1.10, 67,
          dest : 255.255.255.255, 68
          yiaddr : 165.229.1.4
          transaction ID : 655
          TTL : 3600 ]
```
> [Claude 보충] 여기서 TTL은 IP 헤더의 TTL이 아니라 DHCP가 알려주는 **임대 기간(lease time, 초 단위)** 이다. (3600초 = 1시간)

위와 같이 DHCP를 통해서 새로 접속한 호스트는 IP 주소를 할당받게 되지만 DHCP 서버가 모든 서브넷에 존재하지 않을 수 있다. 대신, 각 서브넷에 DHCP Relay Agent를 설치하여 DHCP 서버가 존재하는 서브넷으로 DHCP 메시지를 전달하도록 한다.

# HTTP(Hyper Text Transfer Protocol)
HTTP는 웹 브라우저와 웹 서버 간의 통신을 위한 프로토콜이다. HTTP는 TCP를 기반으로 동작하며, 요청(Request)과 응답(Response)으로 이루어진다.

## WWW(World Wide Web)와 HTTP
WWW는 인터넷 상에서 정보를 공유하기 위한 시스템이다. HTTP는 WWW에서 정보를 주고받기 위한 프로토콜이다.
WEB 페이지는 복수의 Objects로 구성되어 있으며 오브젝트는 HTML 문서, 이미지, 동영상 등을 지칭한다.
각 오브젝트는 URL(Uniform Resource Locator)이라는 고유한 이름을 가지고 있으며, URL은 다음과 같은 구조를 가진다.
```
    http://www.example.com:80/path/to/resource?query=string#fragment
```
URI(Uniform Resource Identifier)는 URL을 포함하는 상위 개념이다. URL은 리소스의 **위치**를 나타내고, URI는 리소스를 **식별**하는 데 사용된다.
> [Claude 보충] 원본에는 "URL은 이미 존재하고 있다는 것을 전제로 한다"고 적혀 있었는데, URL이 가리키는 리소스가 실제로 존재한다는 보장은 없다(404가 그 예). 위치를 알려 준다는 점만 기억하면 된다.

## Web service
인터넷에서 우리가 접속하고자 하는 도메인으로 접속하였다고 해보자. 그 도메인은 웹 서버를 운영하며 우리에게 웹 페이지를 제공하는데 HTML을 기반으로 제공된다.

## HTTP Protocol의 특징
HTTP는 **응용 계층(7계층)** 에서 동작하며 전송 계층의 TCP를 기반으로 동작한다. HTTP는 요청(Request)과 응답(Response)으로 이루어져 있으며, 요청은 클라이언트가 서버에게 보내는 메시지이고, 응답은 서버가 클라이언트에게 보내는 메시지이다. (Request-Response Protocol)

- 클라이언트는 서버의 TCP 80(8080) 포트로 접속한다.
- 서버와 클라이언트 사이에 HTTP 메시지를 주고받는다.
- 이후 TCP 연결을 끊는다. (HTTP 1.0)
- HTTP에서의 서버는 클라이언트의 과거 요구에 대해서 기억하지 않는다. (Stateless)

## HTTP 전송의 성능 개선
HTTP는 1.0에서 1.1로 발전하면서 성능 개선을 위해 여러 가지 기능이 추가되었다.
```
    HTTP 1.0
        - 요청(Request)과 응답(Response) 후 TCP 연결을 끊는다. [Non-persistent]

    위는 매 오브젝트 요청마다 TCP 연결을 새로 맺어야 하므로 성능이 저하된다.

    HTTP 1.1
        - 요청(Request)과 응답(Response) 후에도 TCP 연결을 유지한다. [Persistent]
        - 앞선 요청의 응답을 기다리지 않고 다음 요청을 연속해서 보낸다. [Pipelining]

    HTTP/2
        - 하나의 TCP 연결에서 여러 개의 요청과 응답을 동시에 섞어서 처리한다. [Multiplexing]
```
하나의 웹 페이지 안에 여러 오브젝트가 있으므로, TCP 연결을 유지(Persistent)하면 오브젝트마다 연결을 새로 맺는 비용이 사라져 성능이 향상된다.
> [Claude 보충] 원본에는 Multiplexing이 HTTP 1.1 항목에 적혀 있고 Pipelining과 설명이 똑같이 반복되어 있었다. Multiplexing은 HTTP/2에서 도입된 기능이고, Pipelining은 응답을 기다리지 않고 요청을 연달아 보내는 방식이다.

## HTTP Request
HTTP Request Method는 요청 메시지의 첫 줄(Request line)에 ASCII 텍스트로 작성되며 사람이 읽을 수 있는 형태이다. 여러 가지 Method 중 대표적으로 많이 사용되는 GET, POST, PUT, DELETE에 대해서 알아보자.
| Method | 설명 |
|--------|------|
| GET    | 서버로부터 리소스를 가져온다. (read) |
| POST   | 서버에 데이터를 제출한다. (create) |
| PUT    | 서버에 데이터를 저장한다. (update) |
| DELETE | 서버로부터 리소스를 삭제한다. (delete) |

## HTTP Response
HTTP Response는 서버가 클라이언트의 요청에 대해 응답하는 메시지이다. HTTP Response는 상태 코드(Status Code)와 함께 전송되며, 상태 코드는 요청이 성공적으로 처리되었는지, 실패했는지 등을 나타낸다.

상태 코드의 예시는 아래와 같은 것들이 있다.
| 상태코드 | 의미 |
|----------|------|
| 200      | OK (요청이 성공적으로 처리됨) |
| 404      | Not Found (요청한 리소스를 찾을 수 없음) |
| 400      | Bad Request (잘못된 요청) |
| 505      | HTTP Version Not Supported (지원하지 않는 HTTP 버전) |

## 쿠키와 세션
앞서 HTTP는 Stateless하다고 언급했었다. 즉, 서버는 클라이언트의 과거 요구에 대해서 기억하지 않는다. 하지만 웹 서비스에서는 사용자의 상태를 유지해야 하는 경우가 많다. 이를 위해 쿠키(Cookie)와 세션(Session)을 사용한다.

- Cookie
    - 클라이언트 측에 저장되는 작은 데이터 조각
    - 사용자의 상태를 유지하기 위해 서버가 클라이언트에게 전송
    - 클라이언트는 이후 요청 시 쿠키를 함께 전송하여 서버가 사용자를 식별할 수 있도록 함
    - 매번 HTTP Request 시 쿠키를 전송하므로 보안에 취약할 수 있음

- Session
    - 서버 측에 저장되는 사용자 상태 정보
    - 사용자가 로그인하면 서버는 세션을 생성하고, 세션 ID를 클라이언트에게 전송
    - 클라이언트는 이후 요청 시 세션 ID를 전송하여 서버가 사용자를 식별할 수 있도록 함
    - 세션은 서버에서 관리되므로 보안이 상대적으로 높음

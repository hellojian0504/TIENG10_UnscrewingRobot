import serial
import time


# 아두이노 ide에서 com 번호 확인하기
arduino = serial.Serial(
    "COM5",
    115200,
    timeout=10
)


# UNO는 Serial port가 열리면 reset될 수 있으므로 잠시 기다림
time.sleep(2)


# 이전 데이터 비우기
arduino.reset_input_buffer()


def goto(x, y):

    command = f"GOTO {x:.3f} {y:.3f}\n"

    print("보냄:", command.strip())

    arduino.write(
        command.encode()
    )


    while True:

        response = (
            arduino
            .readline()
            .decode(errors="ignore")
            .strip()
        )

        if response:
            print("Arduino:", response)


        if response.startswith("DONE"):
            break


# 현재 위치를 원점으로 설정
arduino.write(b"ZERO\n")

time.sleep(0.2)


# 테스트
goto(10, 0)

goto(10, 10)

goto(0, 0)


arduino.close()

// XY Plotter Controller
// Arduino UNO + Dual Stepper Shield

// 나중에 pinMap 확인하고 수정해야 할 것 같습니다.
// X축 모터
int X_DIR_PIN  = 4;
int X_STEP_PIN = 5;

// Y축 모터
int Y_STEP_PIN = 6;
int Y_DIR_PIN  = 7;


// YOLO에서 구한 좌표를 실제 거리로 변환하기

// 한 바퀴 회전할 때 1.8도씩 회전
// GT2 20T, pitch 2 mm라면 이론상 5 steps/mm
float X_STEPS_PER_MM = 5.0;
float Y_STEPS_PER_MM = 5.0;


// Arduino가 기억하는 현재 위치
long currentXSteps = 0;
long currentYSteps = 0;


const unsigned int STEP_DELAY_US = 1500;


// STEP 신호

void stepPulse(int pin)
{
  digitalWrite(pin, HIGH);
  delayMicroseconds(5);

  digitalWrite(pin, LOW);
}


// XY 동시에 이동하도록 설정

void moveRelativeSteps(long dx, long dy)
{
  digitalWrite(
    X_DIR_PIN,
    dx >= 0 ? HIGH : LOW
  );

  digitalWrite(
    Y_DIR_PIN,
    dy >= 0 ? HIGH : LOW
  );

  long xSteps = abs(dx);
  long ySteps = abs(dy);

  long totalSteps = max(xSteps, ySteps);

  if (totalSteps == 0)
    return;


  long xError = 0;
  long yError = 0;


  for (long i = 0; i < totalSteps; i++)
  {
    xError += xSteps;
    yError += ySteps;

    bool doX = false;
    bool doY = false;


    if (xError >= totalSteps)
    {
      doX = true;
      xError -= totalSteps;
    }

    if (yError >= totalSteps)
    {
      doY = true;
      yError -= totalSteps;
    }


    if (doX)
      digitalWrite(X_STEP_PIN, HIGH);

    if (doY)
      digitalWrite(Y_STEP_PIN, HIGH);


    delayMicroseconds(5);


    if (doX)
      digitalWrite(X_STEP_PIN, LOW);

    if (doY)
      digitalWrite(Y_STEP_PIN, LOW);


    delayMicroseconds(STEP_DELAY_US);
  }
}


// 목표 위치로 mm 기준으로 정확하게 이동하도록 하기

void gotoMM(float xMM, float yMM)
{
  long targetXSteps =
    round(xMM * X_STEPS_PER_MM);

  long targetYSteps =
    round(yMM * Y_STEPS_PER_MM);


  long dx =
    targetXSteps - currentXSteps;

  long dy =
    targetYSteps - currentYSteps;


  moveRelativeSteps(dx, dy);


  currentXSteps = targetXSteps;
  currentYSteps = targetYSteps;
}


// 시작
void setup()
{
  Serial.begin(115200);
  Serial.setTimeout(100);

  pinMode(X_DIR_PIN, OUTPUT);
  pinMode(X_STEP_PIN, OUTPUT);

  pinMode(Y_DIR_PIN, OUTPUT);
  pinMode(Y_STEP_PIN, OUTPUT);

  Serial.println("READY");
}


// python으로부터 신호 받아오기
void loop()
{
  if (Serial.available() == 0)
    return;


  String command =
    Serial.readStringUntil('\n');

  command.trim();


 // 원점 정렬

  if (command == "ZERO")
  {
    currentXSteps = 0;
    currentYSteps = 0;

    Serial.println("ZEROED");

    return;
  }


// XY축으로 이동하기

  if (command.startsWith("GOTO "))
  {
    int spacePosition =
      command.indexOf(' ', 5);

    if (spacePosition == -1)
    {
      Serial.println("ERROR");
      return;
    }


    float x =
      command
      .substring(5, spacePosition)
      .toFloat();

    float y =
      command
      .substring(spacePosition + 1)
      .toFloat();


    gotoMM(x, y);


    Serial.print("DONE ");

    Serial.print(x, 3);

    Serial.print(" ");

    Serial.println(y, 3);

    return;
  }


  Serial.println("UNKNOWN COMMAND");
}

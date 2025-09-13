//#define BLINKER_WIFI         // 使用 WiFi 模式
//#include <Blinker.h>
//
//char auth[] = "9e80832ffb2f";     // 从 Blinker App 获取
//char ssid[] = "CXGF_Tim";         // 路由器名称
//char pswd[] = "HTTPS443!";         // WiFi 密码
//
//const int LEDPIN = 0;                 // GPIO0 (HUZZAH 板载LED)
//bool LEDStatus = false;
//
//// 定义一个 Blinker 按钮组件（在 App 内添加一个按钮，并命名为 "btn-led"）
//BlinkerButton Button1("btn-led");
//
//// 按钮回调函数
//void button1_callback(const String & state) {
//  if (state == "on") {
//    digitalWrite(LEDPIN, LOW);       // 板载LED低电平点亮
//    LEDStatus = true;
//    Blinker.print("LED 已开启");
//    Button1.print("on");
//  }
//  else if (state == "off") {
//    digitalWrite(LEDPIN, HIGH);      // 高电平熄灭
//    LEDStatus = false;
//    Blinker.print("LED 已关闭");
//    Button1.print("off");
//  }
//}
//
//// 心跳包回调：返回LED当前状态
//void heartbeat() {
//  Button1.print(LEDStatus ? "on" : "off");
//}
//
//void setup() {
//  pinMode(LEDPIN, OUTPUT);
//  digitalWrite(LEDPIN, HIGH);
//
//  Serial.begin(115200);
//  // 初始化 Blinker
//  Blinker.begin(auth, ssid, pswd);
//  // 按钮回调绑定
//  Button1.attach(button1_callback);
//  // 绑定心跳函数，App 每次连接都会主动获取当前LED状态
//  Blinker.attachHeartbeat(heartbeat);
//}
//
//void loop() {
//  Blinker.run();    // 必须在 loop 中持续调用
//}
//



//#define BLINKER_WIFI         // 使用 WiFi 模式
//#include <Blinker.h>
//
//char auth[] = "9e80832ffb2f";     // 从 Blinker App 获取
//char ssid[] = "CXGF_Tim";         // 路由器名称
//char pswd[] = "HTTPS443!";        // WiFi 密码
//
//const int LEDPIN = 0;             // GPIO0 (HUZZAH 板载LED)
//bool LEDStatus = false;
//
//// 定义一个 Blinker 按钮组件
//BlinkerButton Button1("btn-led");
//
//// 按钮回调函数
//void button1_callback(const String & state) {
//  BLINKER_LOG("收到按钮指令: ", state);
//  
//  if (state == "on") {
//    digitalWrite(LEDPIN, LOW);       // 板载LED低电平点亮
//    LEDStatus = true;
//    Blinker.print("LED 已开启");
//    Button1.print("on");            // 立即更新按钮状态
//    Button1.color("#FF0000");       // 可选：设置按钮颜色为红色表示开启
//  }
//  else if (state == "off") {
//    digitalWrite(LEDPIN, HIGH);      // 高电平熄灭
//    LEDStatus = false;
//    Blinker.print("LED 已关闭");
//    Button1.print("off");           // 立即更新按钮状态
//    Button1.color("#FFFFFF");       // 可选：设置按钮颜色为白色表示关闭
//  }
//  
//  // 确保状态被发送
//  delay(10);
//}
//
//// 心跳包回调：返回LED当前状态
//void heartbeat() {
//  BLINKER_LOG("心跳包回调，当前LED状态: ", LEDStatus ? "开启" : "关闭");
//  
//  // 读取实际的GPIO状态来确保同步
//  bool actualState = (digitalRead(LEDPIN) == LOW);
//  LEDStatus = actualState;
//  
//  if (LEDStatus) {
//    Button1.print("on");
//    Button1.color("#FF0000");
//  } else {
//    Button1.print("off");  
//    Button1.color("#FFFFFF");
//  }
//}
//
//// 数据回调函数 - 处理App发送的数据
//void dataRead(const String & data) {
//  BLINKER_LOG("接收到数据: ", data);
//  
//  if (data == "on") {
//    button1_callback("on");
//  } else if (data == "off") {
//    button1_callback("off");
//  }
//}
//
//void setup() {
//  // 初始化GPIO
//  pinMode(LEDPIN, OUTPUT);
//  digitalWrite(LEDPIN, HIGH);  // 初始状态：熄灭
//  LEDStatus = false;
//  
//  // 初始化串口
//  Serial.begin(115200);
//  BLINKER_DEBUG.stream(Serial);
//  
//  // 初始化 Blinker
//  Blinker.begin(auth, ssid, pswd);
//  
//  // 绑定回调函数
//  Button1.attach(button1_callback);
//  Blinker.attachHeartbeat(heartbeat);
//  Blinker.attachData(dataRead);
//  
//  BLINKER_LOG("ESP01S Blinker 初始化完成");
//}
//
//void loop() {
//  Blinker.run();    // 必须在 loop 中持续调用
//}


//#define BLINKER_WIFI         // 使用 WiFi 模式
//#include <Blinker.h>
//
//char auth[] = "9e80832ffb2f";     // 从 Blinker App 获取
//char ssid[] = "CXGF_Tim";         // 路由器名称
//char pswd[] = "HTTPS443!";        // WiFi 密码
//
//const int RELAY_PIN = 0;          // GPIO0 连接继电器
//const unsigned long RELAY_ON_TIME = 1000;  // 继电器闭合时间（1秒）
//
//bool relayActive = false;         // 继电器是否正在工作
//unsigned long relayStartTime = 0; // 继电器开始工作的时间
//
//// 定义一个 Blinker 按钮组件
//BlinkerButton PowerButton("btn-power");
//
//// 按钮回调函数
//void powerButton_callback(const String & state) {
//  BLINKER_LOG("收到开机指令: ", state);
//  
//  // 只响应按下动作，忽略具体的 on/off 状态
//  if (state == "on" || state == "tap") {
//    startPowerSequence();
//  }
//}
//
//// 启动开机序列
//void startPowerSequence() {
//  if (relayActive) {
//    BLINKER_LOG("继电器正在工作中，忽略此次操作");
//    Blinker.print("继电器正在工作中...");
//    return;
//  }
//  
//  BLINKER_LOG("启动开机序列");
//  
//  // 激活继电器
//  digitalWrite(RELAY_PIN, LOW);     // 继电器闭合（根据你的继电器模块，可能需要改为HIGH）
//  relayActive = true;
//  relayStartTime = millis();
//  
//  // 更新App显示
//  PowerButton.print("on");
//  PowerButton.color("#FF0000");     // 红色表示正在执行
//  Blinker.print("正在执行开机操作...");
//  
//  BLINKER_LOG("继电器已闭合");
//}
//
//// 停止开机序列
//void stopPowerSequence() {
//  BLINKER_LOG("停止开机序列");
//  
//  // 断开继电器
//  digitalWrite(RELAY_PIN, HIGH);    // 继电器断开（根据你的继电器模块，可能需要改为LOW）
//  relayActive = false;
//  
//  // 更新App显示
//  PowerButton.print("off");
//  PowerButton.color("#FFFFFF");     // 白色表示待机状态
//  Blinker.print("开机操作完成");
//  
//  BLINKER_LOG("继电器已断开");
//}
//
//// 心跳包回调
//void heartbeat() {
//  // 总是显示为可用状态，除非继电器正在工作
//  if (relayActive) {
//    PowerButton.print("on");
//    PowerButton.color("#FF0000");
//  } else {
//    PowerButton.print("off");
//    PowerButton.color("#00FF00");   // 绿色表示准备就绪
//  }
//}
//
//// 数据回调函数
//void dataRead(const String & data) {
//  BLINKER_LOG("接收到数据: ", data);
//  
//  if (data == "power" || data == "on") {
//    startPowerSequence();
//  }
//}
//
//void setup() {
//  // 初始化GPIO
//  pinMode(RELAY_PIN, OUTPUT);
//  digitalWrite(RELAY_PIN, HIGH);    // 初始状态：继电器断开（根据模块可能需要改为LOW）
//  relayActive = false;
//  
//  // 初始化串口
//  Serial.begin(115200);
//  BLINKER_DEBUG.stream(Serial);
//  
//  // 初始化 Blinker
//  Blinker.begin(auth, ssid, pswd);
//  
//  // 绑定回调函数
//  PowerButton.attach(powerButton_callback);
//  Blinker.attachHeartbeat(heartbeat);
//  Blinker.attachData(dataRead);
//  
//  BLINKER_LOG("ESP01S 电脑开机控制器初始化完成");
//  Blinker.print("系统就绪，可以执行开机操作");
//}
//
//void loop() {
//  Blinker.run();
//  
//  // 检查继电器定时器
//  if (relayActive && (millis() - relayStartTime >= RELAY_ON_TIME)) {
//    stopPowerSequence();
//  }
//  
//  // 添加小延时避免看门狗重启
//  delay(10);
//}


// 反转极性
#define BLINKER_WIFI         // 使用 WiFi 模式
#include <Blinker.h>

char auth[] = "9e80832ffb2f";     // 从 Blinker App 获取
char ssid[] = "CXGF_Tim";         // 路由器名称
char pswd[] = "HTTPS443!";        // WiFi 密码

const int RELAY_PIN = 0;          // GPIO0 连接继电器
const unsigned long RELAY_ON_TIME = 1000;  // 继电器闭合时间（1秒）

bool relayActive = false;         // 继电器是否正在工作
unsigned long relayStartTime = 0; // 继电器开始工作的时间

// 定义一个 Blinker 按钮组件
BlinkerButton PowerButton("btn-power");

// 按钮回调函数
void powerButton_callback(const String & state) {
  BLINKER_LOG("收到开机指令: ", state);
  
  // 只响应按下动作，忽略具体的 on/off 状态
  if (state == "on" || state == "tap") {
    startPowerSequence();
  }
}

// 启动开机序列
void startPowerSequence() {
  if (relayActive) {
    BLINKER_LOG("继电器正在工作中，忽略此次操作");
    Blinker.print("继电器正在工作中...");
    return;
  }
  
  BLINKER_LOG("启动开机序列");
  
  // 激活继电器
  digitalWrite(RELAY_PIN, HIGH);     // 继电器闭合（根据你的继电器模块，可能需要改为HIGH）
  relayActive = true;
  relayStartTime = millis();
  
  // 更新App显示
  PowerButton.print("on");
  PowerButton.color("#FF0000");     // 红色表示正在执行
  Blinker.print("正在执行开机操作...");
  
  BLINKER_LOG("继电器已闭合");
}

// 停止开机序列
void stopPowerSequence() {
  BLINKER_LOG("停止开机序列");
  
  // 断开继电器
  digitalWrite(RELAY_PIN, LOW);    // 继电器断开（根据你的继电器模块，可能需要改为LOW）
  relayActive = false;
  
  // 更新App显示
  PowerButton.print("off");
  PowerButton.color("#FFFFFF");     // 白色表示待机状态
  Blinker.print("开机操作完成");
  
  BLINKER_LOG("停止供电，继电器回到初始位置");
}

// 心跳包回调
void heartbeat() {
  // 总是显示为可用状态，除非继电器正在工作
  if (relayActive) {
    PowerButton.print("on");
    PowerButton.color("#FF0000");
  } else {
    PowerButton.print("off");
    PowerButton.color("#00FF00");   // 绿色表示准备就绪
  }
}

// 数据回调函数
void dataRead(const String & data) {
  BLINKER_LOG("接收到数据: ", data);
  
  if (data == "power" || data == "on") {
    startPowerSequence();
  }
}

void setup() {
  // 初始化GPIO
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);     // 初始状态：继电器断开
  relayActive = false;
  
  // 初始化串口
  Serial.begin(115200);
  BLINKER_DEBUG.stream(Serial);
  
  // 初始化 Blinker
  Blinker.begin(auth, ssid, pswd);
  
  // 绑定回调函数
  PowerButton.attach(powerButton_callback);
  Blinker.attachHeartbeat(heartbeat);
  Blinker.attachData(dataRead);
  
  BLINKER_LOG("ESP01S 电脑开机控制器初始化完成");
  Blinker.print("系统就绪，可以执行开机操作");
}

void loop() {
  Blinker.run();
  
  // 检查继电器定时器
  if (relayActive && (millis() - relayStartTime >= RELAY_ON_TIME)) {
    stopPowerSequence();
  }
  
  // 添加小延时避免看门狗重启
  delay(10);
}

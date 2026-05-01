# andes_technology 資料夾說明

這份文件說明 `andes_technology` 裡面各資料夾的用途。這個資料夾看起來主要是在測試 Andes / 晶心相關 Arduino 板子的 UART、GPIO、WiFi、毫米波雷達與紅外線感測器。

## 總覽

`andes_technology` 內主要分成：

- `libraries`：放 Arduino 函式庫。
- `sketch_*`：放不同日期建立的測試程式。

## 資料夾內容

### `libraries`

放在 `andes_technology` 裡面的函式庫資料夾。

目前裡面主要有：

- `BMC81M001`：BEST MODULES 的 WiFi 模組函式庫。

這個函式庫用 UART 控制 WiFi 模組，裡面包含：

- `src`：主要函式庫程式。
- `examples`：WiFi 應用範例。
- `README.md`、`library.properties`、`keywords.txt`：函式庫說明與 Arduino IDE 設定檔。

`BMC81M001` 範例包含：

- `http_get`：HTTP GET 測試。
- `TCP`：TCP 連線測試。
- `ThingSpeak`：連接 ThingSpeak。
- `ThingSpeakPublish`：上傳資料到 ThingSpeak。
- `ThingSpeakSubscribe`：從 ThingSpeak 訂閱資料。
- `Aliyun_Iot`：連接阿里雲 IoT。
- `ONENET`：連接 ONENET 平台。

### `sketch_dec21a`

UART 傳送與接收測試。

內容：

- 使用 `Serial.begin(115200)`。
- 每秒送出 `123`。
- 如果收到資料，會回傳收到的字元，再送出 `999`。

用途：

- 測試 UART TX / RX 是否正常。
- 測試序列埠收發資料。

旁邊的 `uart tx rx測試.txt` 是這個測試的備註。

### `sketch_dec21b`

毫米波雷達 UART 測試。

內容：

- 使用 UART 與毫米波雷達通訊。
- 傳送雷達設定指令。
- 設定跌倒偵測功能。
- 設定靈敏度。
- 設定跌倒判斷時間。
- 設定雷達安裝高度。
- 解析雷達回傳封包。

用途：

- 測試 Andes 板子能不能透過 UART1 與毫米波雷達收發資料。
- 測試雷達跌倒偵測封包是否能被讀到。

旁邊的 `晶心用uart1接送毫米波雷達.txt` 是這個測試的備註。

### `sketch_dec21c`

GPIO 控制蜂鳴器 / LED 測試。

內容：

- 使用 GPIO 腳位輸出。
- 程式中有 `LED_PIN D4`。
- 透過 `pinMode`、`digitalWrite` 控制輸出。

用途：

- 測試 D4 或指定 GPIO 是否可以控制蜂鳴器、LED 或其他輸出元件。

旁邊的 `gpio控制蜂鳴器.txt` 是這個測試的備註。

### `sketch_dec24a`

WiFi AT 指令測試。

內容：

- 使用 UART 傳送 AT 指令給 WiFi 模組。
- 測試 `AT`、`AT+RST`、`AT+GMR`、`AT+CIFSR`、`AT+CWMODE`。
- 連接 WiFi SSID。
- 建立 TCP 連線。
- 嘗試送出資料到伺服器。

用途：

- 測試 WiFi 模組是否能正常連線。
- 測試 TCP server 是否能連上。
- 測試 AT 指令流程是否正確。

旁邊的 `WIFI.txt` 是這個測試的備註。

### `sketch_dec25b`

WiFi + 毫米波雷達整合測試。

內容：

- WiFi 使用 UART0。
- 毫米波雷達使用 UART1。
- WiFi 透過 AT 指令連線到 TCP server。
- 雷達初始化後開始接收封包。
- 偵測到跌倒或人體動作後，送資料到 server。

用途：

- 測試 WiFi 和毫米波雷達能不能同時工作。
- 測試雷達事件能不能透過 TCP 傳到電腦或後端。

### `sketch_dec26a`

按鈕與 GPIO 狀態切換測試。

內容：

- D7 設為按鈕輸入，使用 `INPUT_PULLUP`。
- D6、D5 設為輸出。
- 每按一次 D7，`stateCount` 會在 0、1、2 之間切換。
- D6 / D5 會依照狀態輸出不同組合。

用途：

- 測試按鈕輸入。
- 測試 D6 / D5 輸出。
- 可用來切換不同模式，例如 8 小時、6 小時、測試秒數等。

### `sketch_dec26b`

AMG8833 / BMS26M833 紅外線熱感測器 I2C 測試。

內容：

- 使用 `Wire` 直接讀取 I2C。
- 掃描 AMG8833 位址 `0x68` 或 `0x69`。
- 讀取熱敏電阻溫度。
- 讀取 8x8 共 64 個溫度點。
- 以 CSV 方式輸出溫度資料。

用途：

- 測試紅外線熱感測器是否接線正確。
- 測試 I2C 讀取是否正常。
- 不依賴函式庫，直接讀暫存器，適合除錯硬體。

## 簡單分類

- UART 基本測試：`sketch_dec21a`
- 毫米波雷達測試：`sketch_dec21b`
- GPIO / 蜂鳴器 / LED 測試：`sketch_dec21c`
- WiFi AT 指令測試：`sketch_dec24a`
- WiFi + 雷達整合：`sketch_dec25b`
- 按鈕與狀態輸出：`sketch_dec26a`
- 紅外線熱感測器 I2C 測試：`sketch_dec26b`

## 備註

部分程式註解顯示為亂碼，應該是檔案編碼不同造成的。不過從檔名、程式變數、函式名稱與英文註解可以判斷主要用途。

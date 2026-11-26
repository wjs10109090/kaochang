# 智能考场人脸识别选座系统

基于 Qt 5.14 + OpenCV 3.4 + SQLite（QSQLITE 驱动）的考场选座与身份核验程序：摄像头实时检测人脸，开考时录入人脸样本并随机分配座位，离场时刷脸核验，考勤结果可导出 CSV。

## 功能

- 设置考试科目与参考人数（30–50 人）
- 按人数动态生成 **6 列**座位网格，每格一个 `QLabel`
- 摄像头实时预览，Haar 级联检测人脸并用红框标注
- **开考（录入）**：截取人脸 → 灰度 → 缩放到 100×100 → LBPH `update()` 写入 `face.xml`，同时随机挑一个空座位，把该考生的人脸贴到座位上
- **结束考试（核验）**：对当前人脸 `predict()` 识别身份 → 用标签在 `map` 里反查座位与姓名 → 确认后写入结束时间
- 一键导出考勤记录到 `data.csv`（标签、姓名、开始时间、结束时间）

## 技术要点

- **视频采集**：`VideoCapture.open(0)` + `startTimer(50)`，每 50 ms 取一帧；`flip` 做镜像，`cvtColor` 转灰度，`equalizeHist` 均衡化以提升暗光下的识别率
- **显示优化**：`Mat` 直接以 `QImage::Format_BGR888` 封装（共享像素内存，不逐像素拷贝）后转 `QPixmap` 显示
- **人脸检测**：`CascadeClassifier` 加载 `haarcascade_frontalface_alt2.xml`
- **人脸识别**：`LBPHFaceRecognizer`，增量 `update()` 训练、`save()/load()` 持久化到 `face.xml`，`setThreshold(150)` 过滤陌生人
- **标签设计**：以数据库自增主键 `stu_label`（`last_insert_rowid()`）作为人脸标签，保证唯一且能反查考生
- **座位分配**：`gridLayout->addWidget(label, i/6, i%6)` 生成网格；用 `objectName == "1"` 标记已占用；`rand()%stuCount` 随机选座，撞到已占用就重试
- **数据层**：`MySql` 单例封装 `QSqlDatabase("QSQLITE")`，库文件 `kaochang.db`，`create table if not exists stu_info(...)` 自动建表，时间由 `datetime('now','localtime')` 生成
- **导出**：`QFile` + `QTextStream` 写 CSV

## 环境依赖

| 依赖 | 说明 |
| --- | --- |
| Qt 5.14 | `widgets`、`sql` |
| OpenCV 3.4 | MinGW 编译版 |
| 摄像头 | 必需，代码中使用 0 号设备 |

## 编译与运行

1. `kaochang.pro` 里的 `INCLUDEPATH` / `LIBS` 是开发者本机路径（`D:/opencv/opencv3.4-install/...`），**请改成你自己的 OpenCV 路径**
2. `mainwindow.cpp` 里级联分类器 XML 的路径同样是写死的绝对路径，按本机 OpenCV 安装位置修改
3. Qt Creator 打开 `kaochang.pro`，构建运行
4. 首次运行会在构建目录生成 `kaochang.db`；第一次录入人脸后生成 `face.xml`

## 说明

- `mysql.cpp` / `mysql.h` 实际使用的是 Qt 自带的 **QSQLITE** 驱动，并未连接 MySQL，文件名是早期命名遗留，不必按字面理解。
- 人脸识别用的是传统 Haar + LBPH 方案，属于课程作业/演示级别，不是生产级方案。
- `face.xml`、`*.db`、`data.csv` 均为运行时数据，已加入 `.gitignore`，不随仓库分发。

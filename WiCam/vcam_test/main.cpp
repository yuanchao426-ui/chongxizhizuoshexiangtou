#include <windows.h>
#include <softcam/softcam.h>
#include <cstdint>
#include <cstdio>
#include <vector>

constexpr int W = 1080, H = 1920;

// 像素顺序为 BGR，从上到下排列
static void fillRect(std::vector<uint8_t>& f, int x0, int y0, int w, int h,
                     uint8_t b, uint8_t g, uint8_t r) {
    for (int y = y0; y < y0 + h && y < H; ++y)
        for (int x = x0; x < x0 + w && x < W; ++x) {
            uint8_t* p = &f[(static_cast<size_t>(y) * W + x) * 3];
            p[0] = b; p[1] = g; p[2] = r;
        }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    scCamera cam = scCreateCamera(W, H, 30.0f);
    if (!cam) {
        std::puts("创建虚拟摄像头失败（是否已有另一个实例在运行？）");
        return 1;
    }
    std::puts("测试画面输出中，关闭窗口即可退出。");

    // 背景：从左到右依次为 红、绿、蓝
    std::vector<uint8_t> base(static_cast<size_t>(W) * H * 3);
    fillRect(base, 0,   0, 360, H, 0, 0, 200);
    fillRect(base, 360, 0, 360, H, 0, 200, 0);
    fillRect(base, 720, 0, 360, H, 200, 0, 0);
    // 左上角白色方块，用于判断方向和镜像
    fillRect(base, 40, 40, 200, 200, 255, 255, 255);

    std::vector<uint8_t> frame;
    for (int n = 0;; ++n) {
        frame = base;
        fillRect(frame, 0, (n * 10) % H, W, 16, 255, 255, 255);  // 移动横线
        scSendFrame(cam, frame.data());  // 按 30fps 自动控制节奏
    }
}
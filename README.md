# Arm_act_ws

レスキューロボット Aosagi のアームとグリッパーを実機で動かすための ROS 2 Humble ワークスペースです。URDF とメッシュ、MoveIt Servo、Dynamixel のドライバー、RViz パネル、非常停止信号の受信ノードを含みます。

[ResCon2026_ws の `0799c51`](https://github.com/Y-Nakashima000000/ResCon2026_ws/tree/0799c517b2a5172d2a77832ee310f1d53fab9aaa) から分離しました。ゲームパッド割り当てなどの実機向け修正を使うため、元の MoveIt 2.5.9 ソースを同梱しています。

## ビルド

Ubuntu 22.04 に ROS 2 Humble、`rosdep`、`colcon` を用意し、`rosdep` の初期設定を済ませてから実行します。

```bash
git clone https://github.com/Y-Nakashima000000/Arm_act_ws.git
cd Arm_act_ws
source /opt/ros/humble/setup.bash
rosdep update
rosdep install --from-paths src --ignore-src --rosdistro humble -y
colcon build --symlink-install --cmake-args -DBUILD_TESTING=OFF
source install/setup.bash
```

## 実機で起動

Dynamixel の接続先は `/dev/DXL1`、非常停止用シリアルの接続先は `/dev/ttyXAO0` です。ロボット側でデバイス名とアクセス権限を確認し、元のゲームパッドを接続してください。非常停止ノードは外部から届く `/emergency` をシリアルに中継します。アームを動かす前に、実機の非常停止経路が機能することを確認してください。

```bash
ros2 launch aosagi_bringup aosagi_arm_setup.launch.py
```

アーム単体起動では、MoveIt Servo のゲームパッド入力は起動時から有効です。外部の `/mode/current` で入力を有効にする運用では、起動引数に `standalone_arm_mode:=false` を指定してください。

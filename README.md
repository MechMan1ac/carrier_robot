Upload the "detect_test.py" and "main_motor_control.cpp" for actual robot 

For only testing person detection with LEDs, upload the "detect_test.py" and "led_test.cpp"    

Library needed for "detect_test.py":

 - ultralytics
 - opencv
 - pyrealsense2
 - pyserial
 - numpy

Library needed for "main_motor_control.cpp" and "led_test.cpp":

 - PPMReader by Aapo Nikkilä

find /usr/local/lib ~/librealsense/build -name "pyrealsense2*.so" -exec cp {} ~/carrier_robot/.venv/lib/python3*/site-packages/ \;
sudo ldconfig

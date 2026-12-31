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

cp /usr/local/lib/python3*/site-packages/pyrealsense2* ~/cv_project/venv/lib/python3*/site-packages/
sudo ldconfig

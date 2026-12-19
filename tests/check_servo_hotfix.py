"""Compile and execute the six actual Servo sketches using mock GPIO/Servo."""
from pathlib import Path
import subprocess
import tempfile
ROOT = Path(__file__).resolve().parents[1]
cases = [
    ("examples/07_Servo/07_Servo.ino", "kickCube", True),
    ("examples/08_Integrate/08_Integrate.ino", "kickCube", True),
    ("examples/10_Final_Mission/10_Final_Mission.ino", "kickCube", True),
    ("lessons/07_Servo/07_Servo.ino", "kickCube", False),
    ("lessons/08_Integrate/08_Integrate.ino", "kickCube", False),
    ("lessons/11_Final_Integrated_Project/11_Final_Integrated_Project.ino", "performServoAction", True),
]
with tempfile.TemporaryDirectory() as temp:
    for i, (path, action, ess) in enumerate(cases):
        output = Path(temp) / str(i)
        cmd = ["g++", "-std=c++11", "-Wall", "-Wextra", "-Itests/servo_hotfix_stubs",
               "-Isrc", "-I.", f'-DSKETCH="{path}"', f"-DACTION={action}",
               "tests/check_servo_hotfix.cpp"]
        if ess:
            cmd += ["-DESS_API", "src/Board.cpp", "src/Drive.cpp"]
        subprocess.run(cmd + ["-o", str(output)], cwd=ROOT, check=True)
        subprocess.run([str(output)], check=True)
        print(path, "PASS", flush=True)
print("6/6 Servo hotfix mock tests passed (not hardware testing).")

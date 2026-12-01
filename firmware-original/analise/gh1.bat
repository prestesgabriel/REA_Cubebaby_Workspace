@echo off
set JAVA_HOME=C:\Users\prest\tools\jdk21
set PATH=%JAVA_HOME%\bin;%PATH%
call C:\Users\prest\tools\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat C:\Users\prest\tools\proj cube_%1 -import "C:\Users\prest\OneDrive\Desktop\Musica\CubeSuite\bin\up\cubebaby_A_20220706.up" -overwrite -processor ARM:LE:32:Cortex -loader BinaryLoader -loader-baseAddr %1 -scriptPath C:\Users\prest\tools\ghscripts -postScript CubeReport.java

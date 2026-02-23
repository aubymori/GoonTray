goontray.exe: main.obj goontray.res
	link /nologo /subsystem:windows /machine:x86 /entry:main /out:build\goontray.exe \
	build\main.obj build\goontray.res \
	kernel32.lib user32.lib shell32.lib

main.obj: build
	cl /c /Fo"build\main.obj" main.c

goontray.res: build
	rc /fo build\goontray.res goontray.rc

build:
	md build

clean:
	rd /s /q build
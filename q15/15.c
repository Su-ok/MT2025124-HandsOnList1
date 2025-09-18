/*  
================================================================================================================
Name: 15.c
Author: Suchir Okram
Description: Write a program to display the environmental variable of the user (use environ).
Date: 6th Sep, 2025
================================================================================================================
*/

#include<stdio.h>
#include<stdlib.h>
extern char **environ;

int main() {
    char **env=environ;
    printf("User environment variables: \n\n");
    for(; *env!=NULL; env++) {
        printf("%s\n", *env);
    }
    return 0;
}

/* 
================================================================================================================
SAMPLE OUTPUT:

    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q15$ gcc 15.c -o 15
    suchir-okram@Suchir-OMEN:~/Documents/handsOnList1/q15$ ./15
    User environment variables: 

    SHELL=/bin/bash
    SESSION_MANAGER=local/Suchir-OMEN:@/tmp/.ICE-unix/2383,unix/Suchir-OMEN:/tmp/.ICE-unix/2383
    QT_ACCESSIBILITY=1
    COLORTERM=truecolor
    XDG_CONFIG_DIRS=/etc/xdg/xdg-ubuntu:/etc/xdg
    XDG_MENU_PREFIX=gnome-
    GNOME_DESKTOP_SESSION_ID=this-is-deprecated
    GNOME_SHELL_SESSION_MODE=ubuntu
    SSH_AUTH_SOCK=/run/user/1000/keyring/ssh
    MEMORY_PRESSURE_WRITE=c29tZSAyMDAwMDAgMjAwMDAwMAA=
    XMODIFIERS=@im=ibus
    DESKTOP_SESSION=ubuntu
    GTK_MODULES=gail:atk-bridge
    DBUS_STARTER_BUS_TYPE=session
    PWD=/home/suchir-okram/Documents/handsOnList1/q15
    LOGNAME=suchir-okram
    XDG_SESSION_DESKTOP=ubuntu
    XDG_SESSION_TYPE=wayland
    SYSTEMD_EXEC_PID=2383
    XAUTHORITY=/run/user/1000/.mutter-Xwaylandauth.94X2B3
    HOME=/home/suchir-okram
    USERNAME=suchir-okram
    IM_CONFIG_PHASE=1
    LANG=en_US.UTF-8
================================================================================================================
*/
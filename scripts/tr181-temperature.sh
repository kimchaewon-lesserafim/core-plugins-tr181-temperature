#!/bin/sh

source /usr/lib/amx/scripts/amx_init_functions.sh
[ -f /etc/environment ] && source /etc/environment
ulimit -c ${ULIMIT_CONFIGURATION:-0}
name="tr181-temperature"

case $1 in
    start|boot)
        ${name} -D
        ;;
    stop|shutdown)
        process_stop_shutdown ${name} 5
        ;;
    debuginfo)
        ba-cli "TemperatureStatus.?"
        ;;
    restart)
        $0 stop
        sleep 1
        $0 start
        ;;
    *)
        echo "Usage : $0 [start|boot|stop|shutdown|debuginfo|restart]"
        ;;
esac

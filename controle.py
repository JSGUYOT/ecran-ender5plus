# Parle à l'écran par USB sans le redémarrer.  python3 controle.py etat | "page 3" | photo fichier.ppm | ecoute 20
import os,sys,time,select,termios,tty
f=os.open("/dev/ttyUSB0",os.O_RDWR|os.O_NOCTTY|os.O_NONBLOCK); tty.setraw(f); a=termios.tcgetattr(f); a[4]=a[5]=termios.B115200; a[2]&=~termios.HUPCL; termios.tcsetattr(f,termios.TCSANOW,a)
def lire(t,fin=None,taille=0):
    b=b""; q=time.time()+t
    while time.time()<q:
        if select.select([f],[],[],.2)[0]: b+=os.read(f,65536)
        if fin and fin in b and len(b)-b.index(fin)-len(fin)>=taille: break
    return b
i=1
while i<len(sys.argv):
    c=sys.argv[i]; i+=1
    if c=="ecoute": print(lire(float(sys.argv[i])).decode("utf8","replace")); i+=1
    elif c=="photo":
        os.write(f,b"photo\n"); b=lire(90,b"PHOTO\n",768000); b=b[b.index(b"PHOTO\n")+6:][:768000]; o=bytearray()
        for k in range(0,len(b)-1,2): v=b[k]|b[k+1]<<8; o+=bytes((v>>11<<3,(v>>5&63)<<2,(v&31)<<3))
        open(sys.argv[i],"wb").write(b"P6 800 480 255\n"+o.ljust(1152000,b"\0")); print("photo",len(b)); i+=1
    else: os.write(f,c.encode()+b"\n"); print(lire(1).decode("utf8","replace").strip())

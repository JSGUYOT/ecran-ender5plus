import glob,sys
from PIL import Image
F=sorted(glob.glob("sim/images/[0-9]*.png")); F=[f for f in F if not sys.argv[2:] or any(a in f for a in sys.argv[2:])]; c=2; W=800;H=480
p=Image.new("RGB",(c*W+10,((len(F)+c-1)//c)*(H+10)),(70,70,70))
for i,f in enumerate(F): p.paste(Image.open(f),(i%c*(W+10),i//c*(H+10)))
p.save(sys.argv[1])

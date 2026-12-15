"""Generate jaw animation from the supplied live performance. Needs Python 3 and FFmpeg."""
import subprocess, array, math, bisect, sys
def make(path):
    samples = array.array("h",subprocess.check_output(["ffmpeg","-v","error","-i",path,"-ac","1","-ar","16000","-af","highpass=f=180,lowpass=f=1650","-f","s16le","-"]))
    # Pose keys read from the webcam: time, expression floor and jaw excursion.
    keys = [
        (0,.0,.0),(2.08,.01,.0),(2.22,.05,.68),(3.3,.08,.68),(3.59,.015,.2),
        (3.78,.18,.95),(4.08,.18,.94),(4.53,.68,.99),(4.69,.89,1),(4.99,.82,1),
        (5.12,.23,.7),(5.32,.06,.1),(5.9,.025,.04),(6.61,.01,.1),(6.87,.23,.89),
        (7.15,.46,.98),(7.47,.03,.4),(7.72,.025,.6),(8,.13,.85),(9.2,.065,.77),
        (9.74,.19,.95),(10.34,.17,.85),(10.54,.025,.2),(10.95,.03,.35),(11.36,.13,.92),
        (12.19,.22,.96),(12.52,.025,.24),(12.82,.1,.77),(13.79,.052,.7),(14.6,.01,.32),
        (14.9,.06,.76),(16.25,.01,.69),(17.43,.035,.63),(18.15,.005,.12),(18.68,.02,.7),
        (19,.05,.72),(21,.025,.66),(22,.1,.72),(25,.08,.83),(27,.12,.91),(28.18,.24,.99),
        (29.9,.19,1),(30.23,.53,1),(30.8,.03,.54),(31.06,.09,.86),(31.34,.23,1),
        (32.14,.08,.61),(32.3,.02,.07),(32.7,.01,.2),(32.9,.28,1),(33.06,.89,1),
        (33.39,.84,1),(33.49,.09,.75),(33.8,.05,.55),(36.67,.025,.55),(36.86,.01,.1),
        (37.32,.02,.65),(38.65,.01,.57),(39.15,.05,.75),(40.82,.09,.71),(41.16,.34,.91),
        (41.57,.02,.55),(41.91,.01,.04),(43.24,.012,.08),(43.45,.06,.64),(44.55,.1,.65),(44.9,.005,.0)]
    def jaw(t):
        k=bisect.bisect_right(keys,(t,2,2))
        a,b,c=keys[k-1]
        d,e,f=keys[k]
        w=(t-a)/(d-a)
        low=b+w*(e-b)
        high=c+w*(f-c)
        # Anticipatory opening, non-linear loudness and local dynamic range.
        i=int(16000*(t+.024))
        pulse=samples[max(0,i-304):i+304]
        level=math.sqrt(sum(v*v for v in pulse)/max(1,len(pulse)))
        strength=min(1,max(0,(level-270)/4550))**.67
        return low+(high-low)*strength
    data=[jaw(i/30) for i in range(1344)]
    with open("mouth.txt","w") as dst:
        for i,v in enumerate(data):
            dst.write("%.5f\n"%(.18*data[max(0,i-1)]+.68*v+.14*data[min(len(data)-1,i+1)]))
if __name__=="__main__":make(sys.argv[1] if len(sys.argv)>1 else "live.mp4")

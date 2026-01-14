# Bachelors-thesis
Repo for Bachelors thesis work by Johan Porkholm and Ari-Pekka Ronkainen

Name of thesis: Activating the parasympathetic nervous system using a programmable object

Short description: Plan is to study and build programmable object that kids and adults can use
to calm by activating parasympathetic nervous system. Activation will be do through guiding the users breathing.
"Toy" will include microprosessor, few sensors and a powersource.

In this repository we will store documents and code for our project

Pseudocode for our project:

alustus blaablaa
asdlkfjaslödjfa
sadlfjasldkf
sdalkjlkdjasfö
asdfjdas

float aika = 0;
int idlecounter = 0;



funktio_mittaa_aikaa(flag){
if(idlecounter > 15 sekunttia vastaava määrä countereita){
RTC.OFF
return;
}

aika = RTC.measurement;
RTC.on;
flag = 0;
return;
}
if (!flag){
idlecounter++;
return;

accelometri_funktio(){
mittaa dataa
liike
if(liike > 20 && liike < 21){
flag = 1;
}
}

funktio_aika(){
aika = RTC.measure;
RTC.on;
}

funktio mikä_ledit(aika){
if (aika < 3){
ledit pois päältä;
punanen led päälle;
}
if (3<aika<4){
ledit pois päältä;
keltanen led päälle;
}
if (4<aika<20){
ledit pois päältä;
vihreä led;
}
else {
kaikki ledit pois päältä
}
}

idleMode(){
RTC.off;
deepSleep;
}

while(true){
if (idlecounter > 30 sekunnin edestä counttereita){
idleMode();
accelometri_funktio();
mittaa_aikaa();
mikä_ledit();


}

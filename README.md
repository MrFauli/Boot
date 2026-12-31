# ⛵ Das Boot
![Das Boot auf dem Maschteich in Hannover](doku_bilder/et_Boot_11Zukunst_Maschteich.jpeg)
Unser kleines Modell Boot auf dem Maschteich in Hannover


## 📄 Die Aufgabe
Jedem Schnupper-Kurs an dem [Beruflichen Gymnasium Technik](https://bbs-me.de/berufliches-gymnasium/berufliches-gymnasium) im Fach Elektrotechnik wird die Aufgabe gegeben, aus einem Motor, ein paar LEDs, Batterien & Solarzellen ein fahrendes Boot zu bauen.
Da dies aber innerhalb von einem Nachmittag umsetzbar ist, das Boot einfach nur geradeaus Fahren würde und wohl etwas zu langweilig wäre, haben wir das Ganze ernster genommen.


[Von der ZuKunst aus Hannover](https://open-island.org/zukunst/) haben wir ein Modell ihres Original Bootes, welches auf der Ihme fährt erhalten.
Dieses haben wir nicht nur motorisiert, sondern auch noch steuerbar gemacht.

## ⚡Verbaute Hardware
- Zwei ESP32, ein Herz für das Boot, welches alles zentral steuert und einer für noch mehr Reichweite, falls gewünscht.
- Ein [RC-Modul & Fernbedienung](https://de.aliexpress.com/item/1005013745333303.html?spm=a2g0o.imagesearchproductlist.main.1.24219SGh9SGhqU&algo_pvid=4d35d42a-d5e6-47ca-9368-7e91e2d0f27a&algo_exp_id=4d35d42a-d5e6-47ca-9368-7e91e2d0f27a&pdp_ext_f=%7B"order"%3A"-1"%2C"fromPage"%3A"search"%7D&pdp_npi=6%40z%21R%2110.89%214.79%21%21%2175.10%2133.03%21%400b88ab6717987467916195791e0f79%2112000062060745840%21sea%21DE%210%21X%211%210%21n_tag%3A-29919%3Bd%3A7c6a01ba%3Bm03_new_user%3A-29895&curPageLogUid=lko9UDC71mXz&utparam-url=scene%3Aimage_search%7Cquery_from%3Apc_web_image_search%7Cx_object_id%3A1005013745333303%7C_p_origin_prod%3A), mit welcher das Boot gesteuert werden kann
- [Servo zum Links/Rechts lenken](https://www.roboter-bausatz.de/p/sg90-9g-micro-servomotor?ref=ga&gad_source=1&gad_campaignid=12461217733&gclid=CjwKCAiAl9jZBhBkEiwAyPbaHTpVB8wUc3BtLojtSCblfZWUfCmWQB28Muexf0dW-0GQM2QZW3Ql9xoCJCkQAvD_BwE)
- Motor und Bootsschraube
- [Motorcontroller L289](https://www.roboter-bausatz.de/p/l298n-motortreiber-mit-doppelter-h-bruecke).
- Eine Powerbank für den ESP32 und 12V Akkus für den Motor(treiber). Außerdem von 12V ca. 4,8V an den Servo.
- Ein paar LEDs, eine Diode, eine HUPE und Solarmodule(6V)
- Schalter zum Wechseln zwischen ESP-Now oder WLAN-Betrieb.

![Foto von oben](doku_bilder/et_Boot_11Zukunst_ObenTechnik.jpeg)


## Arten das Boot zu steuern
1. Ganz simpel, per Fernbedienung, nach Vorne oder Hinten und Links oder Rechts. Ca. 24 Meter Reichweite.
2. Per Handy, indem der ESP-32 ein WLAN eröffnet, in welches man sich einloggt. Per Web-App, die über den ESP32 läuft, kann man dann steuern und Funktionen wie HUPE oder Warnblinklicht nutzen. Ca. 20–50 Meter Reichweite.
![Handysteuerung](doku_bilder/SteuerungPerHandy.jpeg)
3. 50 Meter sind natürlich nicht genug Reichweite, weshalb ein zweiter ESP32 eingeschaltet werden kann und sich per ESP-Now (internes Protokoll) mit dem anderen ESP verbindet. Wir selber verbinden uns mit dem ESP an Land und steuern ihn ganz normal per Handy.
Dadurch haben wir über 100 Meter Reichweite!
Um zwischen direkten Betrieb und zweitem ESP zu wechseln, gibt es einen Schalter, der vor dem Benutzen auf den jeweiligen Modus gestellt sein muss.
Die Fernbedienung gibt immer und hat Priorität.


![Das Boot in der Kröpcke-Uhr](doku_bilder/et_Boot_11Zukunst_hinten.jpeg)
![Das Original auf der Ihme](doku_bilder/originalZukunst.jpeg)
Das Original Boot auf der Ihme in Hannover.

---
Das Projekt wurde im Frühjahr 2025 durchgeführt, das Boot wurde von der ZuKunst gestellt und ist wieder bei denen. Der Code kann genutzt werden, alle PINS und Verbindungen sind dem Code zu entnehmen und auf das jeweilige ESP-Board anzupassen.

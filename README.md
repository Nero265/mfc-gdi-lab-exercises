# MFC GDI Lab Exercises (Računarska grafika)

Ovaj repozitorijum sadrži rešenja laboratorijskih vežbi iz predmeta **Računarska grafika**, rađenih u programskom jeziku C++ korišćenjem **MFC (Microsoft Foundation Classes)** i **GDI (Graphics Device Interface)** alata u Visual Studio okruženju.

## 🛠 Tehnologije i alati
* **Jezik:** C++
* **Okruženje:** Visual Studio 2026
* **Tehnologija:** MFC / Win32 API / GDI (Graphics Device Interface)

## 📌 Kratak opis urađenog rada (LV01)
Projekat demonstrira osnove rada sa GDI grafičkim kontekstom (`CDC`) unutar MFC `CView` arhitekture:
- **Upravljanje kontekstom uređaja (`CDC`):** Korišćenje `CDC` klase i osnovnih GDI objekata (`CPen`, `CBrush`) za iscrtavanje geometrijskih figura i Tangram slagalice bez funkcija automatskog ispunjavanja (`FloodFill`).
- **Interakcija sa korisnikom:** Rukovanje događajima sa tastature (`OnChar` / `OnKeyDown`) radi dinamičke kontrole prikaza i uključivanja/isključivanja pozadinske mreže (grida).
- **Geometrijske transformacije i crtanje:** Implementacija funkcija za iscrtavanje proizvoljnih i pravilnih poligona pomoću trigonometrijskih funkcija.

## 📌 Kratak opis urađenog rada (LV02)
Vežba prikazuje rad sa **svetskim transformacijama** u GDI-ju. Cilj je iscrtavanje generičkog kaktusa (500x500 piksela):
- **Transformacije:** Implementirane funkcije `Translate`, `Scale` i `Rotate` koje množe tekuću transformacionu matricu (`ModifyWorldTransform`, mod `GM_ADVANCED`) sa leve ili desne strane.
- **Hijerarhijsko crtanje:** Svaki zglob kaktusa je koordinatni početak za grane koje iz njega izlaze (levo množenje, lokalni koordinatni sistem). Stanje transformacije se čuva i vraća pomoću `GetWorldTransform` / `SetWorldTransform`.
- **Metafajlovi:** Delovi kaktusa sa bodljama učitavaju se iz EMF metafajlova (`cactus_part.emf`, `cactus_part_light.emf`) i iscrtavaju sa `PlayMetaFile`, uz skaliranje širine prema broju grana.
- **Interakcija:** Taster `G` uključuje/isključuje mrežu, a svetliji delovi kaktusa rotiraju se tasterima `A`/`D` i `Q`/`E`.

> Napomena: EMF fajlovi moraju biti u radnom direktorijumu aplikacije (npr. folder projekta ili `Debug` / `x64\Debug`).

## 📌 Kratak opis urađenog rada (LV03)
Vežba obuhvata rad sa **bitmapama**, **piksel manipulacijom**, **transparentnošću** i **double buffering** tehnikom u GDI-ju. Cilj je sklapanje 3x3 slagalice (*Mona Puzzle*) od 9 pojedinačnih delova:
- **Svetske transformacije:** Implementirane funkcije `Translate`, `Scale`, `Rotate` i `Mirror` koje množe tekuću matricu transformacije (`ModifyWorldTransform` u `GM_ADVANCED` modu) sa leve ili desne strane.
- **Učitavanje i filtriranje piksela:** Delovi slagalice (`p1.bmp` – `p9.bmp`) učitavaju se pomoću pomoćne `DImage` biblioteke. Direktnim pristupom DIB baferu (`GetDIBBits`), svaki deo se konvertuje u nijanse sive (`gr = 64 + (R + G + B) / 3`), dok je jedan deo (`p6.bmp`) izdvojen i obojen u plavu nijansu (dodatni zadatak), uz čišćenje zelenih ivica radi preciznog uklapanja.
- **Transparentnost bitmapa:** U funkciji `DrawPuzzlePiece` generiše se monohromatska maska na osnovu boje pozadine gornjeg levog piksela, a transparentno iscrtavanje se realizuje kombinacijom rasterskih operacija (`SRCAND` za masku i `SRCPAINT` za sliku) uz primenu svetskih transformacija.
- **Anti-Flicker (Double Buffering):** Kompletno iscrtavanje mreže i delova slagalice vrši se u memorijskom kontekstu uređaja (`memDC` sa kompatibilnom bitmapom), a gotova slika se u jednom koraku prenosi na ekran pomoću `BitBlt` (uz potisnuto brisanje pozadine u `OnEraseBkgnd`).
- **Interakcija:** Plavo obojeni deo slagalice se inicijalno prikazuje van table i pomera se tasterima sa strelicama (`VK_LEFT`, `VK_RIGHT`, `VK_UP`, `VK_DOWN`) sve dok se ne uklopi na svoje mesto.

> Napomena: Slike delova slagalice (`p1.bmp` – `p9.bmp`) moraju se nalaziti u radnom direktorijumu aplikacije (npr. folder projekta ili `Debug` / `x64\Debug`).

## 📌 Kratak opis urađenog rada (LV04)
Vežba prelazi sa GDI-ja na **3D grafiku u OpenGL-u** (MFC `CView` + klasa `CGLRenderer`). Cilj je iscrtavanje molekula od 8 kuglica (K1–K8) sa vezama, uz okretanje dela molekula i kamere:
- **Primitive bez gotovih funkcija:** Sfera (`DrawSphere`), cilindar (`DrawCylinder`) i kupa (`DrawCone`) crtaju se ručno iz temena, pomoću parametarskih jednačina sa uglovima (`GL_QUAD_STRIP`, `GL_TRIANGLE_FAN`). Nisu korišćene `gluSphere`, `gluCylinder`, `glutSolidSphere` i `glutSolidCone`.
- **Pomoćni objekti:** `DrawAxis` (x crvena, y zelena, z plava) i `DrawGrid` (mreža u ravni y = 0), kao i `DrawBall` i `DrawBond` (obična veza – cilindar, kupasta veza – kupa; žuta ili siva boja).
- **Hijerarhijsko crtanje molekula:** U `DrawFigure` svaka kuglica ima svoj lokalni koordinatni sistem čija +y osa gleda duž veze ka prethodnoj kuglici. Veza se zadaje okretom (rotacija oko lokalne y ose), otklonom (rotacija oko lokalne z ose) i dužinom, a stanje matrice se čuva i vraća pomoću `glPushMatrix` / `glPopMatrix`.
- **Okretanje dela molekula:** Kuglice iza žute veze K1–K2 (K2, K3, K4, K5, K6) rotiraju se oko ose te veze; ugao se prosleđuje kao parametar `angle` funkciji `DrawFigure`.
- **Kamera:** Pozicija kamere se računa iz sfernih koordinata (elevacija, azimut, udaljenost) i postavlja pomoću `gluLookAt`, a perspektivna projekcija pomoću `gluPerspective` u `Reshape`. Uključen je Z-bafer (`GL_DEPTH_TEST`), bez osvetljenja – svaki deo se crta samo svojom bojom (`glColor`).
- **Interakcija:**
 
| Taster | Akcija |
|--------|--------|
| `O` / `P` | okretanje žutog dela molekula za +10° / −10° |
| `←` / `→` | okretanje kamere oko modela (azimut) |
| `↑` / `↓` | podizanje / spuštanje kamere (elevacija) |
| `+` / `-` | zum (približavanje / udaljavanje) |
 
> Napomena: Projekat je Win32 (x86) i pravljen je za VS 2019 (toolset v142), pa pri otvaranju u novijem Visual Studiju treba prihvatiti **Retarget Projects** (ili instalirati v142 build tools). OpenGL biblioteke se linkuju pomoću `#pragma comment(lib, "opengl32.lib")` i `#pragma comment(lib, "glu32.lib")`.

## 📌 Kratak opis urađenog rada (LV05)
Vežba nastavlja rad u **OpenGL-u** (MFC `CView` + klasa `CGLRenderer`) i bavi se **normalama, materijalima i osvetljenjem**. Cilj je scena sa prostorijom, postoljem i vazom osvetljenom ambijentalnim, direkcionim i trima pozicionim (spot) svetlima:
- **Prostorija:** Kocka 20x20x20 bez prednjeg zida (strana ka kameri). Svaki zid, pod i plafon modelovani su kao pravilna mreža (50x50) malih kvadrata sa normalama okrenutim ka unutrašnjosti. Pošto se osvetljenje računa po temenu, gušća mreža daje pravilniji kružni oblik osvetljene oblasti spot svetla.
- **Postolje:** Sastavljeno od polusfere (`gluSphere` sa clip ravni), valjka (`gluCylinder`) i kutije koja se crta ručno (`DrawBox`). Gornja strana kutije je takođe podeljena na mrežu, da bi se na njoj video krug plavog svetla.
- **Vaza:** 14 slojeva, svaki je zarubljena kupa (`GL_QUAD_STRIP`). Slojevi naizmenično koriste dve boje (RGB 1,0,1 i 0,1,1). Normale se računaju po temenu kao `(h·cos α, r1 − r2, h·sin α)`, pa je prelaz po obimu glatak.
- **Osvetljenje:** Globalno ambijentalno svetlo (`GL_LIGHT_MODEL_AMBIENT`), direkciono svetlo (`GL_LIGHT0`, `w = 0`) i tri pozicione spot svetla (`GL_LIGHT1`–`GL_LIGHT3`, `w = 1`, `GL_SPOT_DIRECTION`, `GL_SPOT_CUTOFF`) u bojama ljubičasta (1,0,1), crvena (1,0,0) i plava (0,0,1). Pozicije svetala se postavljaju posle `gluLookAt`, pa su fiksirana u prostoriji dok se kamera okreće. Za boje materijala koristi se `GL_COLOR_MATERIAL`, a `GL_NORMALIZE` održava normale jediničnim.
- **Normale vaze:** Crtaju se kao zelene linije (`GL_LINES`) od temena u pravcu normale, uz privremeno isključeno osvetljenje.
- **Pozicije svetala:** Na mestu svakog uključenog pozicionog svetla crta se mala kuglica u boji tog svetla.
- **Interakcija:**

| Taster / miš | Akcija |
|--------|--------|
| `R` | uključivanje/isključivanje ljubičastog pozicionog svetla |
| `G` | uključivanje/isključivanje crvenog pozicionog svetla |
| `B` | uključivanje/isključivanje plavog pozicionog svetla |
| `N` | prikaz/sakrivanje normala vaze |
| Levi taster miša + pomeranje | okretanje kamere oko vaze |
| Točkić miša | zum (približavanje / udaljavanje) |



## 🚀 Pokretanje projekta
1. Klonirajte repozitorijum ili preuzmite ZIP fajl.
2. Otvorite `.sln` fajl rešenja (Solution) u **Visual Studio 2026**.
3. Podesite konfiguraciju na **Debug / Release (x86 / x64)**.
4. Pritisnite **F5** da kompajlirate i pokrenete aplikaciju.

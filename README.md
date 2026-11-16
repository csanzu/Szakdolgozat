# Szakdolgozat
IoT eszközök biztonságos távoli firmware-frissítési rendszerének fejlesztése
OTA firmware-disztribúció digitális aláírással, verzióellenőrzéssel, rollback lehetőséggel és eszközazonosítással.
```mermaid
gantt
    title OTA_firm_dist szakdolgozat_1
    dateFormat YYYY-MM-DD
    axisFormat %m.%d

    section Előkészületek
    Tájékozódás, tervezés   :done, a0, 2026-11-06,3d
    Hardver beszerzés      :done, a1, 2026-11-09, 4d
    ESP-IDF install, panel check  :done, a2, 2026-11-10, 3d
    GitHub rep, gitignore               :done, a3, 2026-11-13, 1d
    ESP-IDF projektváz (hello_world)        :done, a4, 2026-11-14, 2d

    section Backend
    Backend váz (manifest, letöltés, napló) :active, b1, 2026-11-16, 3d
    Aláíró és kiadó script                  :b2, after b1, 2d

    section Eszközök
    OTA kliens (esp_https_ota)              :c1, 2026-11-17, 4d
    Első sikeres frissítés                  :milestone, m1, after c1, 0d
    Aláírás-ellenőrzés és rollback          :c2, after c1, 2d
    Rollback működik                        :milestone, m2, after c2, 0d

    section Tesztek
    Tesztkörnyezet (relé, analizátor)       :d1, 2026-11-19, 2d
    Biztonsági tesztek                      :d2, after c2, 3d
    Mérés és kiértékelés                    :d3, 2026-11-25, 2d

    section Dolgozat
    Tervezés, előkészítés                   :e1, 2026-11-07, 3d
    Irodalom, vázlat                        :e2, 2026-11-10, 10d
    Dolgozat írás                      :e3, 2026-11-20, 7d
    Átnézés                                 :e4, 2026-11-27, 1d
    Szakdolgozat 1 leadás                   :milestone, m3, 2026-11-28, 0d
```
A diagram a mermaid.live -val készült.

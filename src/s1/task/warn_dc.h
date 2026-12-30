#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_WARN_HPP)
#define SHENMUE_S1_TASK_WARN_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stdbool.h>
#include <stdint.h>

#if defined(SHENMUE_WARN_OWNER) && defined(SHENMUE_S1_SHC) && \
    (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))

static const char *kWarningPhrases[51] = {
    "メモリーカード",
    "【ポートＡ・拡張ソケット１】",
    "ブロック",
    "ファイル",
    "セーブ",
    "ロード",
    "ください。",
    "　　　3は　い4　　　5いいえ6"
        "　　　00",
    "「初期化」",
    "「しょきか」",
    "b最低「８０C」の空きが必要h20",
    "bさいてい「８０C」のあきがひ"
        "つようh20",
    "よろしいですか？20",
    "00Aを抜き挿ししたり、0電源を切f"
        "壊れる可能性g",
    "00Aを、ぬきさししたり、0でんげ"
        "んを、きfこわれるかのうせいg",
    "が正常に行i始めからやり直q",
    "がせいじょうに0おこなi0はじめ"
        "からやりなおq",
    "が終了a",
    "がしゅうりょうa",
    "0Dメニューで0",
    "01Aが抜けe",
    "01Aがぬけe",
    "00Aを0Bに0挿してG",
    "00Aを0uに0さしてG",
    "0001Aを0チェックしe00Aの",
    "H01EDがみつかりk。0",
    "しました。20",
    "0Eするには、0",
    "のオープンボタンを",
    "して、0［ＤＩＳＣ7］に",
    "ています。",
    "ったりしないでG0Dが",
    "があります。20",
    "です。",
    "われkでした。0",
    "が0できkが、M",
    "ません",
    "TIを行ってG",
    "TJをおこなってG",
    "わないでG20",
    "されているAを0Bに0",
    "めますか？0その",
    "してG20",
    "【E・F】する",
    "00このままEを",
    "きかわってしまいますが、0そ"
        "れでもM",
    "【ポートＡ・かくちょうソケッ"
        "ト１】",
    "されているAを0uに0",
    "したDは、0［ＤＩＳＣ7］のデ"
        "ータです。00",
    "［Ｎｅｗ　Ｇａｍｅ］は、0［"
        "ＤＩＳＣ１］から",
    "フリーバトル］は、0［ＤＩＳ"
        "Ｃ３］",
};

static const char *kWarningLongPhrases[5] = {
    "00H001［クリアD］をEしないで0タイ"
        "トル",
    "001［クリアD］から0ゲームを",
    "するか、0スタートメニューの0"
        "［Ｎｅｗ　Ｇａｍｅ］を",
    "が正常に行i0再試行します。20",
    "がせいじょうに0おこなi0もうい"
        "ちど、",
};

static const char kWarningDiscDigits[] = "０１２３";

static const char *kWarningKanji[28] = {
    "Y抜き挿しを0行n",
    "01Aが挿さっていk。W0K",
    "0001必要C数が不足しe0K",
    "00　H01Aを使用せずに0ゲームを始p"
        "場合r事j",
    "UW0K",
    "0001E中hN",
    "000001ER",
    "000001Eが正常に行われkでした。20",
    "00UW20",
    "0001F中hN",
    "000001FR",
    "00001FP",
    "000Z新規作成してもM",
    "0001Aが0Iされていk。0l20",
    "000001Dを作成a",
    "1AがIされていk。ls行うには、0Io挿"
        "してGK",
    "0001選択w本体c押d入れ替えてG20",
    "0001Dを作成しeN",
    "00　　　H1以前のAと違います。0"
        "以前のAに挿しかえてGs行なった"
        "場合、0全ての内容が書t",
    "000H",
    "0001x始まります。00本体c押して、0"
        "［ＤＩＳＣ１］に入れ替えてG20",
    "0001［７０人y専用のモードです。00"
        "本体c押して、0［ＤＩＳＣ３］"
        "に入れ替えてG20",
    "9A画面へ戻りますか？20",
    "9B始める事はできk。00他のEDを選"
        "択9C選んでG20",
    "0001再開準備中hN",
    "00001再開9D",
    "00001E9D",
    "00001新規作成9D",
};

static const char *kWarningKana[28] = {
    "Yぬきさしを0おこなn",
    "01Aがささっていk。X0L",
    "0001ひつようCすうがふそくしe0L",
    "00　　H01Aをしようせずに0ゲーム"
        "をはじpばあいrことj",
    "VX0L",
    "0001EちゅうhO",
    "000001ES",
    "00001Eがせいじょうに0おこなわれk"
        "でした。20",
    "00VX20",
    "0001FちゅうhO",
    "000001FS",
    "0001FQ",
    "000　ZしんきさくせいしてもM",
    "0001Aが0Jされていk。0m20",
    "000001Dをさくせいa",
    "1AがJされていk。msおこなうには、"
        "0JvさしてGL",
    "0001せんたくwほんたいcおdいれか"
        "えてG20",
    "0001DをさくせいしeO",
    "00　　　　H1まえのAとちがいます"
        "。0まえのAに、さしかえてGsおこ"
        "なったばあい、0すべてのない"
        "ようが、かt",
    "000H",
    "0001xはじまります。00ほんたいcお"
        "して、0［ＤＩＳＣ１］にいれ"
        "かえてG20",
    "0001［７０にんyせんようのモード"
        "です。00ほんたいcおして、0［"
        "ＤＩＳＣ３］にいれかえてG20",
    "9Aがめんへ、もどりますか？20",
    "9Bはじめることはできk。00ほかの"
        "EDをせんたく9CえらんでG20",
    "0001さいかいじゅんびちゅうhO",
    "0001「さいかい」9E「さいかい」し"
        "ます。20",
    "0001E9EEします。20",
    "0001「しんきさくせい」9E「しんき"
        "さくせい」します。20",
};

#elif defined(SHENMUE_WARN_OWNER) && defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)

static const char *kWarningEnglish[31] = {
    "%%%%@1Now checking the memory card.%Do not remove the memory card.@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A.%%A minimum of 80 "
        "free memory blocks%is required to save game data.@2%",
    "%%@1There is not enough%free memory blocks available.%%A minimum of 80 free memory blocks%is required to save "
        "game data.@2%",
    "%              @3YES@4      @5N O@6%%%@1Start a game without a memory card?%%Note that saving or loading of game"
        " data%is not possible without a memory card.%Continue?@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A.%%A minimum of 80 "
        "free memory blocks%is required to save game data.@2%",
    "%%@1Now Saving.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the "
        "memory card.@2%",
    "%%%%%@1Game save is complete.@2%",
    "%%%%%@1Attempt to save game unsuccessful.@2%",
    "%%%@1No memory card is inserted.%%Insert a memory card into%Expansion Socket 1 of Control Port A.@2%",
    "%%@1Now loading.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the "
        "memory card.@2%",
    "%%%%%@1Game load is complete.@2%",
    "%%%%@1Attempt to load game unsuccessful.%Retry loading of the game file.@2%",
    "%%        @3YES@4      @5N O@6%%%@1Unable to locate saved file.%Start a new game?@2%",
    "%%%%@1This memory card has not been formatted.%Format the memory card from the File Menu.@2%",
    "%%%%%@1The file has been created.@2%",
    "@1This memory card has not been formatted.%Format the memory card from the File Menu.%%To save now,%insert a "
        "formatted memory card into%Expansion Socket 1 of Control Port A.%%A minimum of 80 free memory blocks%is required"
        " to save game data.@2%",
    "%%%@1The selected file is data from DISC ^.%%Press the Open Button on the Dreamcast and%replace the current disc"
        " with DISC ^.@2%",
    "%%@1Creating file.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove "
        "the memory card.@2%",
    "%           @3YES@4      @5N O@6%%@1This memory card is different from%the one previously used. Insert the%"
        "previously used memory card.%Saving the game at this time will%cause the contents of this memory%card to be "
        "overwritten.%Continue?@2%",
    "%%%@3YES@4      @5N O@6%%",
    "%%@1A new game can only%be started from DISC 1.%%Press the Open Button%on the Dreamcast and%replace the current "
        "disc with DISC 1.@2%",
    "%%@1The [70 Person Free Battle] is a mode%specific to DISC 3.%%Press the Open Button on the Dreamcast and%"
        "replace the current disc with DISC 3.@2%",
    "%%         @3YES@4      @5N O@6%%%@1Return to title screen without%saving the [Cleared Game File]?@2%",
    "%%@1A game cannot be started%from [Cleared Game File].%%Select another game file%or select [New Game]%from the "
        "Start Menu.@2%",
    "%%@1Loading the [Resume File].%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt "
        "to remove the memory card.@2%",
    "%%%@1Attempt to load%the [Resume File] unsuccessful.%%Retrying.@2%",
    "%%%%@1Attempt to save unsuccessful.%%Retrying.@2%",
    "%%%%@1Attempt to create new file unsuccessful.%%Retrying.@2%",
    "%@1This playdata is for 60Hz display%only which is not compatible%with this monitor.%Please reconnect to a "
        "monitor%that supports 60Hz or VGA monitor.%To play on this monitor,%please restart from a New Game%using a empty"
        " memory card.@2%",
    "%%              @3YES@4      @5N O@6%%%@1Was the test screen displayed properly?@2%",
    "%%@1This playdata is for 50Hz display only%which is not compatible with this monitor.%Please reconnect to a "
        "monitor%that supports 50Hz.%To play on this monitor, please restart%from a New Game using a empty memory card.@2"
        "%",
};

static const char *kWarningSpanish[31] = {
    "%%%%@1Comprobando la unidad VM.%No retires la unidad VM.@2%",
    "%@1No hay una unidad VM conectada.%%Introduce una unidad VM en el puerto%de expansiギn 1, puerto de mando "
        "A.%%Necesitas un mンnimo de 80 bloques de%memoria libres para guardar el juego.@2%",
    "%%%@1No hay suficiente memoria libre.%%Necesitas un mンnimo de 80 bloques de%memoria libres para guardar "
        "el juego.@2%",
    "%            @3Sン@4      @5No@6%%%@1ザContinuar sin la unidad VM?%%Ten en cuenta que sin ella,no%"
        "podrワs guardar ni cargar un juego.%ザQuieres continuar?@2%",
    "%@1No hay una unidad VM conectada.%%Introduce una unidad VM en el puerto%de expansiギn 1, puerto de mando "
        "A.%%Necesitas un mンnimo de 80 bloques de%memoria libres para guardar el juego.@2%",
    "%%@1Guardando...%%Para evitar daァar el archivo, no%apagues la consola ni retires la%unidad VM.@2%",
    "%%%%%@1El juego ha sido guardado.@2%",
    "%%%%%@1No se ha podido guardar el juego.@2%",
    "%%%@1No hay una unidad VM conectada.%%Introduce una VM en el puerto de%expansiギn 1, puerto de mando A.@2%",
    "%%@1Cargando...%%Para evitar daァar el archivo, no%apagues la consola ni retires la%unidad VM.@2%",
    "%%%%%@1El juego ha sido cargado.@2%",
    "%%%%@1No se ha podido cargar el juego.%Intenta cargarlo de nuevo.@2%",
    "%%          @3Sン@4      @5No@6%%%@1No se ha encontrado un archivo%con un juego guardado.%ザComenzar"
        " un juego nuevo?@2%",
    "%%%%@1La unidad VM no estワ formateada.%Formatea la unidad VM en el%Menゲ Archivo.@2%",
    "%%%%%@1Se ha creado el archivo.@2%",
    "@1La unidad VM no estワ formateada.%Formatea la VM desde el Menゲ Archivo.%%Si quieres guardar el "
        "juego ahora,%conecta una unidad VM formateada%en el puerto de expansiギn 1 del%mando A. Necesitas un m"
        "ンnimo de 80%bloques de memoria libres para guardar.@2%",
    "%%%@1El archivo seleccionado contiene datos%del DISCO ^.Por favor, pulsa el botギn%Open en tu Dreamcast y "
        "cambia el disco%actual por el DISCO ^.@2%",
    "%%@1Creando archivo.%%Para evitar daァar el archivo, no%apagues la consola ni retires la%unidad VM.@2%",
    "%               @3Sン@4      @5No@6%%@1Esta unidad VM no es la misma de%antes. Introduce la VM que estabas"
        "%usando anteriormente.%Si guardas el juego ahora, reemplazarワs%el contenido de esta unidad VM.%%ザ"
        "Continuar?@2%",
    "%%%@3Sン@4      @5No@6%%",
    "%%@1Para comenzar un juego nuevo, necesitas%el DISCO 1. Pulsa el botギn Open de tu%%Dreamcast y cambia el "
        "disco actual por%el DISCO 1.@2%",
    "%%@1La modalidad de juego +70 Person%Free Battle+ estワ en el DISCO 3.%%Pulsa el botギn Open de la "
        "consola%y cambia el Disco actual por el DISCO 3.@2%",
    "%%           @3Sン@4      @5No@6%%%@1ザVolver a la pantalla del tンtulo%sin guardar el archivo"
        " +Cleared%Game File+?@2%",
    "%%@1No puedes comenzar un juego desde el%archivo +Cleared Game File+.Selecciona%otro archivo o selecciona +New "
        "Game+%desde el menゲ principal.@2%",
    "%%@1Cargando el +Resume File+.%%Para evitar daァar el archivo, no%apagues la consola ni retires la%"
        "unidad VM.@2%",
    "%%%@1No se ha podido cargar el +Resume%File+. Intentワndolo de nuevo.@2%",
    "%%%%@1No se ha podido guardar.%%Intentワndolo de nuevo.@2%",
    "%%%%@1No se ha podido crear un archivo nuevo.%%Intentワndolo de nuevo.@2%",
    "%@1Este juego guardado estワ configurado%a 60 hz. y no es compatible con este%televisor. Por favor, "
        "conecta un%televisor compatible con 60 hz. o un%monitor VGA. Si quieres jugar con este%televisor, tienes que "
        "comenzar un juego%nuevo con una unidad VM sin un archivo%de Shenmue para 60 hz.@2%",
    "%%             @3Sン@4      @5No@6%%%@1ザSe mostrギ la pantalla correctamente?@2%",
    "%@1Este juego guardado estワ configurado%a 50 hz. y no es compatible con este%televisor. Por favor, "
        "conecta un%televisor compatible con 50 hz.%Si quieres jugar con este televisor,%tienes que comenzar un juego "
        "nuevo%con una unidad VM sin un archivo%de Shenmue para 50 hz.@2%",
};

static const char *kWarningGerman[31] = {
    "%%%%@1Das VM wird ェberprェft.%Bitte das VM nicht entfernen.@2%",
    "%@1Es ist kein VM vorhanden.%%Bitte VM in Slot 1,%Anschluss A einfェgen.%%Zur Spielespeicherung werden "
        "mind.%80 freie Speicherblゥ""cke benゥtigt.@2%",
    "%%@1Es ist nicht genェgend Speicherraum%vorhanden.%%Zur Speicherung werden mind.%80 freie Speicherbl"
        "ゥ""cke benゥtigt.@2%",
    "%              @3Ja@4      @5Nein@6%%%@1Soll das Spiel ohne VM begonnen werden?%%Bitte beachten Sie, dass das "
        "Speichern/%Laden des Spiels ohne VM unmゥglich ist.%Fortfahren?@2%",
    "%@1Es ist kein VM vorhanden.%%Bitte ein VM in Slot 1,%Anschluss A einfェgen.%%Zur Speicherung werden mind."
        "%80 freie Speicherblゥ""cke benゥtigt.@2%",
    "%%@1Speichervorgang...%%Um eine Beschィdigung der Daten%zu vermeiden, bitte weder Dreamcast%abschalten, "
        "noch das VM entfernen.@2%",
    "%%%%%@1Speicherung des Spiels erfolgreich.@2%",
    "%%%%%@1Speicherung war nicht erfolgreich.@2%",
    "%%%@1Es ist kein VM vorhanden.%%Bitte ein VM in Slot 1,%Anschluss A einfェgen.@2%",
    "%%@1Ladevorgang...%%Um eine Beschィdigung der Daten%zu vermeiden, bitte weder Dreamcast%abschalten, noch"
        " das VM entfernen.@2%",
    "%%%%%@1Ladung des Spiels erfolgreich.@2%",
    "%%%%@1Ladung nicht erfolgreich.%Bitte versuchen Sie, erneut zu laden.@2%",
    "%%         @3Ja@4      @5Nein@6%%%@1Die gespeicherten Daten sind%unauffindbar. Soll ein neues%Spiel begonnen "
        "werden?@2%",
    "%%%%@1Dieses VM ist nicht formattiert.%Bitte VM im Datei-Menェ formattieren.@2%",
    "%%%%%@1Die Datei wurde kreiert.@2%",
    "@1Dieses VM ist nicht formattiert.%Bitte VM im Datei-Menェ format-%tieren. Zur Speicherung bitte ein%"
        "formattiertes VM in Slot 1,%Anschluss A einstecken.%%Zur Speicherung werden mind. 80%freie Speicherblゥ""cke"
        " benゥtigt.@2%",
    "%%%@1Die gewィhlte Datei bezieht sich%auf DISC ^.%%Bitte Open-Taste drェcken und die%vorhandene "
        "Disk mit DISC ^ ersetzen.@2%",
    "%%@1Datei wird kreiert.%%Um eine Beschィdigung der Daten%zu vermeiden, bitte weder Dreamcast%abschalten,"
        " noch das VM entfernen.@2%",
    "%           @3Ja@4      @5Nein@6%%@1Dieses VM entspricht nicht dem%vorher benutzten VM. Bitte stecken%Sie das "
        "entsprechende VM ein.%Wenn Sie jetzt speichern, werden%die auf diesem VM befindlichen%Daten ェ"
        "berschrieben.%Fortfahren?@2%",
    "%%%@3Ja@4      @5Nein@6%%",
    "%%@1Ein neues Spiel kann nur mit%DISC 1 begonnen werden.%%Bitte Open-Taste drェcken und die%vorhandene "
        "Disk mit DISC 1 ersetzen.@2%",
    "%%@1Der +70 Person Free Battle+-Modus%steht mit DISC 3 im Zusammenhang.%%Bitte Open-Taste drェcken und "
        "die%vorhandene Disk mit DISC 3 ersetzen.@2%",
    "%%         @3Ja@4      @5Nein@6%%%@1Ohne Speicherung der%+Cleared Game File+%zur Titelseite zurェckkehren?"
        "@2%",
    "%%@1Spiel kann nicht von der%+Cleared Game File+ begonnen%werden. Wィhlen Sie eine andere%Spieldatei oder "
        "+New Game+ im%Startmenェ.@2%",
    "%%@1Ladung der +Resume File+.%%Um eine Beschィdigung der Spieldaten%zu vermeiden, bitte weder Dreamcast%"
        "abschalten, noch VM entfernen.@2%",
    "%%%@1Ladung der +Resume File+%%erfolglos. Erneuter Versuch.@2%",
    "%%%%@1Speicherungsversuch war erfolglos.%%Erneuter Versuch.@2%",
    "%%%%@1Aufstellung neuer Datei erfolglos.%%Erneuter Versuch.@2%",
    "@1Diese Spieldaten sind nur mit 60Hz-Bild-%frequenz kompatibel.%Sie sind mit diesem Bildschirm nicht%kompatibel."
        "%Bitte wィhlen Sie den Modus, der eine%60Hz-Bildfrequenz ermゥglicht oder%wィhlen Sie einen "
        "VGA-Bildschirm.%Um diesen Bildschirm zu benutzen,%mェssen Sie mit einem leeren VM wieder%bei +New Game+ "
        "beginnen.@2%",
    "%%            @3Ja@4      @5Nein@6%%%@1Konnten Sie das Testbild problemlos%auf Ihrem Bildschirm erkennen?@2%",
    "@1Diese Spieldaten sind nur mit 50Hz-Bild-%frequenz Kompatibel.%Sie sind mit diesem Bildschirm nicht%kompatibel."
        "%Bitte wィhlen Sie den Modus, der eine%50Hz-Bildfrequenz ermゥglicht.%Um diesen Bildschirm zu "
        "benutzen,%mェssen Sie mit einem leeren VM wieder%bei +New Game+ beginnen.@2%",
};

static const char *kWarningFrench[31] = {
    "%%%%@1Vニrification du VM.%Ne pas retirer le VM.@2%",
    "%@1Aucun VM trouvニ.%%Insニrez un VM dans le port%d'extension 1 du port de commande A.%%Il vous faut"
        " au moins 80 blocs de mニmoire%libres pour enregistrer le jeu.@2%",
    "%%%@1Blocs libres insuffisants.%%Il vous faut au moins 80 blocs de mニmoire%libres pour enregistrer le "
        "jeu.@2%",
    "%             @3Oui@4      @5Non@6%%%@1Commencer un jeu sans VM ?%%Il ne sera pas possible de sauvegarder%ou de "
        "charger un jeu sans VM.%Continuer ?@2%",
    "%@1Aucun VM trouvニ.%%Insニrez un VM dans le port%d'extension 1 du port de commande A.%%Il vous faut"
        " au moins 80 blocs de mニmoire%libres pour enregistrer le jeu.@2%",
    "%%@1En cours de sauvegarde...%%Ne pas mettre la Dreamcast hors tension,%et ne pas retirer le VM.@2%",
    "%%%%%@1Le jeu a ニtニ sauvegardニ.@2%",
    "%%%%%@1モchec de la sauvegarde.@2%",
    "%%%@1Aucun VM trouvニ.%%Insニrez un VM dans le port%d'extension 1 du port de commande A.@2%",
    "%%@1Chargement...%%Ne pas mettre la Dreamcast hors%tension, et ne pas retirer le VM.@2%",
    "%%%%%@1Chargement terminニ.@2%",
    "%%%%@1Impossible de charger le jeu.%Rニessayez.@2%",
    "%%              @3Oui@4      @5Non@6%%%@1Impossible de trouver le jeu sauvegardニ.%Commencer un nouveau "
        "jeu ?@2%",
    "%%%%@1Ce VM n'est pas formatニ.%Formatez le VM en utilisant le menu%+Fichier+.@2%",
    "%%%%%@1Crニation du fichier terminニe.@2%",
    "@1Ce VM n'est pas formatニ.%Formatez le VM en utilisant le menu%+Fichier+. Pour sauvegarder, insニ"
        "rez%un VM formatニ dans le port d'extension%1 du port de commande A. Il vous faut%au moins 80 blocs de m"
        "ニmoire libres%pour enregistrer le jeu.@2%",
    "%%%@1Le fichier sニlectionnニ est pour le%disque ^.Appuyez sur le bouton%+OPEN+ et remplacez le "
        "disque actuel%par le disque ^.@2%",
    "%%@1Crニation du fichier...%%Ne pas mettre la Dreamcast hors tension,%et ne pas retirer le VM.@2%",
    "%             @3Oui@4      @5Non@6%%@1Ce VM n'est pas celui qui a servi%la derniヌre fois. Insニrez "
        "le mノme VM%que la derniヌre fois.%Les donnニ""es sur ce VM seront ニ""crasニ""es%"
        "si vous sauvegardez le jeu maintenant.%%Continuer ?@2%",
    "%%%@3Oui@4      @5Non@6%%",
    "%%@1Vous pouvez seulement commencer un%nouveau jeu ト partir du disque 1.%%Appuyez sur le bouton +OPEN+ et"
        " remplacez%le disque actuel par le disque 1.@2%",
    "%%@1Le mode +70 Person Free Battle+%est seulement disponible sur le disque 3.%%Appuyez sur le bouton +OPEN+ et "
        "remplacez%le disque actuel par le disque 3.@2%",
    "%%          @3Oui@4      @5Non@6%%%@1Retourner ト l'ニcran du titre sans%sauvegarder le fichier%"
        "+Cleared Game File+?@2%",
    "%%@1Impossible de lancer un jeu ト partir d'un%fichier +Cleared Game File+.%Sニlectionnez un%autre "
        "fichier ou sニlectionnez%+Nouveau jeu+ sur le menu principal.@2%",
    "%%@1Chargement du fichier +Resume File+.%%Ne pas mettre la Dreamcast hors tension,%et ne pas retirer le VM.@2%",
    "%%%@1Impossible de charger le fichier%+Resume File+.%%Deuxiヌme essai en cours...@2%",
    "%%%%@1モchec de la sauvegarde.%%Deuxiヌme essai en cours...@2%",
    "%%%%@1Impossible de crニer un nouveau fichier.%%Deuxiヌme essai en cours...@2%",
    "%@1Ces donnニes sont pour l'affichage en%mode 60Hz. Impossible de l'afficher sur ce%moniteur. Veuillez "
        "recommencer avec%un moniteur compatible 60Hz ou un%moniteur VGA.%Si vous voulez utiliser ce moniteur,%il faut "
        "recommencer en sニlectionnant%+New Game+ avec un VM vide.@2%",
    "%%          @3Oui@4      @5Non@6%%%@1Est-ce que l'ニcran d'essai ニtait%affichニ "
        "correctement ?@2%",
    "%@1Ces donnニes sont pour l'affichage en mode%50Hz. Impossible de l'afficher sur ce%moniteur. Veuillez "
        "recommencer avec un%moniteur compatible 50Hz.%Si vous voulez utiliser ce%moniteur, il faut%recommencer en s"
        "ニlectionnant%+New Game+ avec un VM vide.@2%",
};

#elif !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_WARN_OWNER)
SHEN_INLINE SHEN_CONSTEXPR const char *kLegacySavingMessages[28] = {"%%%%@1Now checking the memory card.%Do not remove the memory card.@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A."
    "%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%%@1There is not enough%free memory blocks available.%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%              @3YES@4      @5N O@6%%%@1Start a game without a memory card?%"
    "%Note that saving or loading of game data%is not possible without a memory card.%Continue?@2%",
    "%@1No memory card is inserted.%%Insert a memory card%in Expansion Socket 1 of Control Port A."
    "%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%%@1Now Saving.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%%%%%@1Game save is complete.@2%", "%%%%%@1Attempt to save game unsuccessful.@2%",
    "%%%@1No memory card is inserted.%%Insert a memory card into%Expansion Socket 1 of Control Port A.@2%",
    "%%@1Now loading.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%%%%%@1Game load is complete.@2%", "%%%%@1Attempt to load game unsuccessful.%Retry loading of the game file.@2%",
    "%%        @3YES@4      @5N O@6%%%@1Unable to locate saved file.%Start a new game?@2%",
    "%%%%@1This memory card has not been formatted.%Format the memory card from the File Menu.@2%", "%%%%%@1The file has been created.@2%",
    "@1This memory card has not been formatted.%Format the memory card from the File Menu.%%To save now,%insert a formatted memory card into"
    "%Expansion Socket 1 of Control Port A.%%A minimum of 80 free memory blocks%is required to save game data.@2%",
    "%%%@1The selected file is data from DISC ^.%%Press the Open Button on the Dreamcast and%replace the current disc with DISC ^.@2%",
    "%%@1Creating file.%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%           @3YES@4      @5N O@6%%@1This memory card is different from%the one previously used. Insert the"
    "%previously used memory card.%Saving the game at this time will%cause the contents of this memory%card to be overwritten.%Continue?@2%",
    "%%%@3YES@4      @5N O@6%%",
    "%%@1A new game can only%be started from DISC 1.%%Press the Open Button%on the Dreamcast and%replace the current disc with DISC 1.@2%",
    "%%@1The [70 Person Free Battle] is a mode%specific to DISC 3.%%Press the Open Button on the Dreamcast and%replace the current disc with DISC 3.@2%",
    "%%         @3YES@4      @5N O@6%%%@1Return to title screen without%saving the [Cleared Game File]?@2%",
    "%%@1A game cannot be started%from [Cleared Game File].%%Select another game file%or select [New Game]%from the Start Menu.@2%",
    "%%@1Loading the [Resume File].%%To avoid damaging the game file,%do not turn the Dreamcast power OFF%or attempt to remove the memory card.@2%",
    "%%%@1Attempt to load%the [Resume File] unsuccessful.%%Retrying.@2%", "%%%%@1Attempt to save unsuccessful.%%Retrying.@2%",
    "%%%%@1Attempt to create new file unsuccessful.%%Retrying.@2%"};
#endif

#if defined(SHENMUE_S1_SHC)
extern const int8_t kWarningLineWidthBuckets[];
#else
extern const int8_t kWarningLineWidthBuckets[42];
#endif

enum { kWarningShowColour = 0x76000000U };

extern int32_t g_warningState;
extern int32_t g_warningMessageIndex;
extern int32_t g_warningChoiceOrDisc;
extern const char *g_warningMessage;
extern uint32_t g_warningShowColour;
extern uint32_t g_warningTargetColour;
extern uint32_t g_warningPackedColour;
extern int32_t g_warningLineBaseX;
extern int16_t g_warningSurfaces[10];
extern int16_t g_warningLineWidths[10];
extern int16_t g_warningPanelX[3];
extern int16_t g_warningPanelY[3];
extern int16_t g_warningPanelWidth[3];
extern int16_t g_warningPanelHeight[3];

void WARN_Callback(TaskData *taskData);
void WRN_CtrlWarning_Enqueue();
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void WRN_SetMessage(int32_t message, int32_t choiceOrDisc);
uint32_t WARN_SetShowColour(uint32_t colour);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
enum { kWarningLineBreak = '0', kWarningGlyphWidth = 26, kWarningTextEncoding = 1 };
#else
enum { kWarningLineBreak = '%', kWarningGlyphWidth = 14, kWarningTextEncoding = 0 };
#endif
#endif

#endif

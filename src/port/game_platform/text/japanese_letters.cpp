// The Japanese version's font (COMMON/INIT.BIN) glyph by glyph, in rows of 20. 0 is an empty cell or one of the font's
// own images; U+E001 to U+E008 are Circle, Triangle, Cross, Square, L1, L2, R1 and R2.
// Generated with AI because no way in hell am I going to manually do that.
#include "game_platform/text/japanese_letters.h"

namespace japanese_letters {

const char16_t kLow[kRows * kColumns + 1] =
    u"0123456789、。'!?「・():"
    u"ABCDEFGHIJKLMNOPQRST"
    u"UVWXYZabcdefghijklmn"
    u"opqrstuvwxyz&Ƶ¥/ 」～—"
    u"あいうえおかきくけこさしすせそたちつてと"
    u"なにぬねのはひふへほまみむめもやゆよらり"
    u"るれろわをんぁぃぅぇぉっゃゅょがぎぐげご"
    u"ざじずぜぞだぢづでどばびぶべぼぱぴぷぺぽ"
    u"アイウエオカキクケコサシスセソタチツテト"
    u"ナニヌネノハヒフヘホマミムメモヤユヨラリ"
    u"ルレロワヲンァィゥェォッャュョヴガギグゲ"
    u"ゴザジズゼゾダヂヅデドバビブベボパピプペ"
    u"ポ,\".…\0+%\0\0\0\0"
    u"腕位衛援央横音課械絵皆階崖格確換艦寄救拠"
    u"鏡具係激決庫悟更購差鎖施視示主首銃勝招乗"
    u"寝振慎真占洗組倉走蔵造側態替脱短柱昼超頂"
    u"登盗道突燃納排背薄板悲匹表敷浮服複閉便弁"
    u"募包法冒北迷滅網有陸了料冷列々永温貨飢球"
    u"軽血原語坑在志氏紙熟侵身草存第停店東闘認"
    u"廃非病平坊模雷類老\0\0\0\0\0\0\0\0\0\0\0"
    u"\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";

const char16_t kHigh[kRows * kColumns + 1] =
    u"悪安案以囲意移遺違井一印引飲隠右運影遠奥"
    u"応押屋憶俺下化何可加家火我画会解回壊界開"
    u"外街獲覚楽掛活完感漢管間関岩頑顔願危器期"
    u"帰機気記貴起久急究級給巨許距供協強恐教興"
    u"業玉禁緊近金苦空君訓兄型形計撃穴件剣嫌建"
    u"検研見鍵険元源現言限古呼後御交効口向好広"
    u"攻構江甲考行高号合込今根左砂再最塞作雑参"
    u"産残仕使始子思死止私設資事字持時次自失室"
    u"質射者車若弱取手守殊酒受収修終襲集住重塾"
    u"出準順所書助女除小将少床消上丈場情色食心"
    u"新申神親進人図水数世制性成整正生青脆昔石"
    u"赤跡切接設説雪絶先戦潜船前全然狙粗操早争"
    u"相窓装像増息足賊続村他多体対待隊代台大題"
    u"達奪誰探弾断段男知地置茶中着注張朝町調長"
    u"直追通定弟程敵的天転点伝田電渡度倒塔島投"
    u"当逃踏頭動同得特読届内謎難二日入熱年念能"
    u"破配買売爆漠箱発抜反番彼扉秘避飛備尾必氷"
    u"品不付夫普父負武部封復払物仏分文聞兵並壁"
    u"別変辺返保捕補母報宝放方砲防僕本満密眠無"
    u"名明命免面目戻問夜役薬訳油由遊予容様溶用"
    u"要欲来頼落利理離立流旅両良量力緑礼連路話";

}  // namespace japanese_letters

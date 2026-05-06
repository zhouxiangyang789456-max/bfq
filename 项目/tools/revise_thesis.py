# -*- coding: utf-8 -*-
"""在原论文 docx 基础上进行正文式修订，并用红色标注新增/修改内容。"""
import os
import sys

from docx import Document
from docx.shared import RGBColor

RED = RGBColor(0xFF, 0x00, 0x00)


def add_red_runs(paragraph, text, bold=False):
    r = paragraph.add_run(text)
    r.font.color.rgb = RED
    r.bold = bold
    return r


def find_para_index(doc, pred):
    for i, p in enumerate(doc.paragraphs):
        if pred(p.text):
            return i
    return -1


def insert_red_before(doc, index_next, lines):
    """在 doc.paragraphs[index_next] 之前插入多个红色段落（保持 lines 顺序）。"""
    if index_next < 0 or index_next >= len(doc.paragraphs):
        anchor = doc.paragraphs[-1]
    else:
        anchor = doc.paragraphs[index_next]
    for line in lines:
        p = anchor.insert_paragraph_before("")
        add_red_runs(p, line)


def append_red(paragraph, text, bold=False):
    """在已有段落末尾追加红色内容。"""
    add_red_runs(paragraph, text, bold=bold)


def replace_para_with_mixed(paragraph, parts):
    """用黑/红混合 run 重写段落。parts: [(text, is_red, bold)]"""
    for run in list(paragraph.runs):
        run.text = ""
    for text, is_red, bold in parts:
        r = paragraph.add_run(text)
        r.bold = bold
        if is_red:
            r.font.color.rgb = RED


def main():
    desktop = r"C:\Users\PC\Desktop"
    src = None
    for f in os.listdir(desktop):
        if not f.endswith(".docx"):
            continue
        if "(5)" in f and "(1)" in f and "副本" not in f:
            src = os.path.join(desktop, f)
            break
    if not src or not os.path.isfile(src):
        print("未找到源论文 docx", file=sys.stderr)
        sys.exit(1)

    out_desktop = os.path.join(desktop, "周向阳论文_正文修订红字版.docx")
    out_desktop_ascii = os.path.join(desktop, "ZhouXiangyang_thesis_formal_revised_red.docx")
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    out_repo = os.path.join(repo_root, "周向阳论文_正文修订红字版.docx")
    doc = Document(src)

    # 1) 摘要与关键词：在原摘要后补充正式论文式内容
    i_kw = find_para_index(doc, lambda t: "关键词" in t and "SQLite" in t)
    if i_kw >= 0 and i_kw + 1 < len(doc.paragraphs):
        append_red(doc.paragraphs[i_kw], "；在线音乐搜索；本地MV；换肤；QSettings")
        insert_red_before(
            doc,
            i_kw,
            [
                "在系统后续完善过程中，本文在原有本地音乐播放、列表管理、歌词同步和数据库持久化等功能基础上，进一步增加了在线音乐搜索、推荐数据异步加载、本地MV管理、界面换肤以及资源删除等功能。在线搜索模块能够根据用户输入的关键词获取音乐信息并跳转至外部页面；MV模块能够对本地视频文件进行列表化管理；换肤模块能够保存用户上次选择的皮肤背景；删除模块则保证本地音乐和MV记录能够与数据库保持同步。上述功能的补充，使系统在实用性、交互性和可扩展性方面得到进一步提高。",
            ],
        )

    i_en_kw = find_para_index(doc, lambda t: t.strip().startswith("Keywords") and "SQLite" in t)
    if i_en_kw >= 0:
        append_red(doc.paragraphs[i_en_kw], "; online music search; local MV; skin theme")
        insert_red_before(
            doc,
            i_en_kw,
            [
                "In the improved version, the system further adds online music search, asynchronous recommendation loading, local MV management, skin theme switching and resource deletion on the basis of the original local playback functions. These functions enhance the practicability, interaction and extensibility of the desktop music player.",
            ],
        )

    # 2) 绪论与意义：补充新增功能背景
    i_bg = find_para_index(doc, lambda t: "市场上开源免费的桌面音乐播放器" in t)
    if i_bg >= 0 and i_bg + 1 < len(doc.paragraphs):
        insert_red_before(
            doc,
            i_bg + 1,
            [
                "与此同时，用户对桌面播放器的要求也不再局限于单纯的音频播放。除了基本的播放、暂停和列表管理之外，用户还希望播放器能够提供更灵活的在线检索入口、更直观的MV资源管理方式，以及更符合个人审美习惯的界面皮肤选择。因此，在保证系统轻量化的前提下，对在线搜索、MV管理、换肤和资源维护功能进行扩展，能够更好地体现桌面音乐播放器的综合应用价值。",
            ],
        )

    i_meaning = find_para_index(doc, lambda t: "第三点，它完整地覆盖了Qt应用" in t)
    if i_meaning >= 0 and i_meaning + 1 < len(doc.paragraphs):
        insert_red_before(
            doc,
            i_meaning + 1,
            [
                "在此基础上，本文新增的在线音乐搜索、换肤记忆和MV管理功能，也能够进一步体现Qt在网络访问、界面组织、多媒体控制和本地持久化方面的综合能力。通过这些功能的扩展，系统不仅完成了传统本地播放器的基本要求，也能够更贴近当前用户对个性化、便捷化和多媒体融合体验的实际需求。",
            ],
        )

    # 3) 核心技术：补充 Qt Network、QtConcurrent、QSettings
    i_ch3 = find_para_index(doc, lambda t: t.strip().startswith("3.") and "系统设计" in t)
    if i_ch3 >= 0:
        insert_red_before(
            doc,
            i_ch3,
            [
                "2.4 网络访问、并发处理与配置保存技术",
                "为了支撑在线音乐搜索和推荐数据加载功能，系统进一步引入了Qt Network模块。该模块中的QNetworkAccessManager能够完成HTTP/HTTPS请求的发送与响应数据的接收，并配合QJsonDocument、QJsonObject和QJsonArray对接口返回的数据进行解析。当运行环境中的TLS组件不完整时，系统还设计了curl和PowerShell方式作为备用请求路径，从而提高网络功能的可用性。",
                "在推荐数据加载过程中，系统采用QtConcurrent将耗时的网络请求放入后台线程中执行，并借助QFutureWatcher在任务完成后通知界面刷新。这样能够避免主界面在加载推荐数据时出现卡顿，使播放器在启动和切换推荐内容时保持较好的响应速度。对于换肤功能，系统使用QSettings保存用户选择的皮肤编号，使程序在下一次启动时可以恢复上次的界面风格。",
            ],
        )

    # 4) 系统设计：把七个模块改为十一个模块，并补充新增模块
    i_core = find_para_index(doc, lambda t: "系统具体核心模块包括以下七个部分" in t)
    if i_core >= 0:
        replace_para_with_mixed(
            doc.paragraphs[i_core],
            [
                ("系统具体核心模块包括以下", False, False),
                ("十一个", True, False),
                ("部分：", False, False),
            ],
        )

    i7 = find_para_index(doc, lambda t: "（7）" in t and "窗口控制" in t)
    if i7 >= 0 and i7 + 1 < len(doc.paragraphs):
        insert_red_before(
            doc,
            i7 + 1,
            [
                "（8）在线音乐搜索模块：实现关键词输入、网络检索、结果展示和外部页面跳转功能。",
                "（9）本地MV管理模块：实现MV文件的添加、列表展示、路径持久化以及播放异常时的兜底打开功能。",
                "（10）换肤模块：提供三种背景皮肤选择，并记录用户上次选择的皮肤样式。",
                "（11）资源删除模块：实现本地音乐和MV记录的删除，并同步更新界面列表、播放队列和数据库记录。",
            ],
        )

    i_db = find_para_index(doc, lambda t: "表3-1" in t and "songs" in t)
    if i_db >= 0 and i_db + 1 < len(doc.paragraphs):
        insert_red_before(
            doc,
            i_db + 1,
            [
                "为适应新增功能，系统在原有MusicInfo表基础上进一步扩展了MvInfo表和UserBehavior表。其中，MvInfo表用于保存本地MV文件路径以及添加时间，能够保证用户重新启动程序后仍然可以看到之前导入的MV列表；UserBehavior表用于记录用户的搜索、推荐点击和收藏等行为，为后续推荐策略优化提供数据基础。",
                "在删除操作中，系统并不是只移除界面上的条目，而是同时执行数据库记录删除、内存列表更新和播放队列刷新。这样能够保证界面层、业务逻辑层和数据存储层之间的数据状态保持一致，避免出现已删除资源再次显示或者播放队列残留的问题。",
            ],
        )

    # 5) 系统实现：修订章节总述并插入 4.8-4.11
    i_impl = find_para_index(doc, lambda t: "一共分成了七个模块" in t)
    if i_impl >= 0:
        append_red(doc.paragraphs[i_impl], " 在后续实现过程中，系统又扩展了在线搜索模块、本地MV管理模块、换肤模块和资源删除模块，使客户端的功能覆盖范围由单一的本地音频播放进一步拓展到在线信息获取、视频资源管理和个性化界面设置等方面。")

    i5 = find_para_index(
        doc, lambda t: ("5." in t and "测试" in t) or t.strip().startswith("5.") and "系统测试" in t.replace(" ", "")
    )
    if i5 < 0:
        i5 = find_para_index(doc, lambda t: t.strip().startswith("5.") and "测试" in t)
    if i5 >= 0:
        insert_red_before(
            doc,
            i5,
            [
                "4.8 在线音乐搜索模块实现",
                "在线音乐搜索模块被设计为独立的页面，并放置在左侧导航栏中。用户进入该页面后，可以在搜索框中输入歌曲名称、歌手名称或者其他关键词。系统接收到关键词后，会通过网络请求获取对应的音乐信息，并将解析出来的歌曲名称、歌手和专辑等内容展示在结果列表中。考虑到本系统主要面向学习和功能展示场景，搜索结果被设计为双击后跳转至第三方音乐页面，而不是直接在本地下载或播放，从而使在线搜索功能和本地播放功能之间保持清晰的边界。",
                "在实现过程中，系统首先使用QNetworkAccessManager完成HTTPS请求，并通过Qt提供的JSON解析类处理返回数据。由于部分Windows环境下Qt 5的TLS组件可能不完整，系统还设计了curl和PowerShell两种备用请求方式。当默认网络请求失败时，程序能够自动切换到备用通道继续完成搜索操作。这样既增强了在线搜索功能的稳定性，也避免了网络环境差异导致界面长时间无响应的问题。",
                "4.9 本地MV管理模块实现",
                "本地MV管理模块是在原有音乐播放功能基础上进行的扩展。系统在左侧导航栏中增加了MV播放页面，页面内部采用左侧MV列表、右侧视频区域的布局方式，使用户能够直观地查看已经导入的MV资源。用户可以通过底部添加按钮选择本地视频文件，系统会把文件路径保存到MvInfo表中，并在界面列表中显示对应的文件名称。程序重新启动后，系统会从数据库中读取MV路径并恢复列表内容。",
                "为了避免MV播放与普通音频播放互相影响，系统为MV功能单独创建了QMediaPlayer和QMediaPlaylist对象，并将其与主音乐播放器分离。这样在播放音频和播放MV之间切换时，可以减少媒体状态冲突。考虑到Qt 5在部分环境下对视频编码格式支持不完整，系统还增加了异常处理逻辑，当内置视频区域无法正常显示画面或者播放器返回错误时，会提示用户并调用系统默认播放器打开本地文件，从而保证MV资源仍然可以被正常查看。",
                "4.10 换肤模块与界面优化实现",
                "换肤模块主要用于提升系统界面的个性化程度。系统新增了换肤页面，并提供三种背景皮肤供用户选择。每一个皮肤选项都以按钮卡片的方式展示，用户点击其中一个皮肤后，系统会立即调用样式设置函数更新主界面的背景图片、文字颜色和局部控件风格。为了使用户体验更加连续，系统使用QSettings保存当前皮肤编号，程序下次启动时会自动读取该编号并恢复上一次选择的界面效果。",
                "同时，系统对左侧导航栏进行了重新整理。推荐按钮被放置在导航区域最上方，并通过更大的高度和字体体现其一级入口的地位；“我的音乐”作为其余音乐功能按钮的分组标签，字号次于推荐按钮；我喜欢、音乐馆、最近播放、在线搜索和MV播放等按钮保持相同的高度与间距；换肤按钮被固定在左侧导航栏底部。这样的布局能够让功能层级更加清晰，也使界面视觉效果更加统一。",
                "4.11 删除功能与数据同步实现",
                "为了增强资源维护能力，系统在底部控制栏中增加了删除按钮。当用户处于音乐馆页面时，系统会读取当前选中的音乐条目，获取其musicId，并从MusicInfo表中删除对应记录，同时刷新本地音乐列表、最近播放列表和播放队列。为了避免相关行为数据长期残留，系统还会同步清理UserBehavior表中与该音乐相关的记录。",
                "当用户处于MV播放页面时，删除按钮会作用于当前选中的MV条目。系统会先停止MV播放器，然后从界面列表、内存路径集合和MvInfo表中移除对应资源。删除完成后，程序会重新选中相邻条目或者提示列表为空。通过这种方式，系统能够保证本地音乐、MV文件路径、播放队列和数据库记录之间保持一致，使资源管理过程更加完整可靠。",
            ],
        )

    # 6) 测试章节补充新增功能测试
    i_result = find_para_index(doc, lambda t: "功能完整性测试结果显示" in t)
    if i_result >= 0:
        insert_red_before(
            doc,
            i_result,
            [
                "5.3.8 在线搜索、MV、换肤与删除功能测试",
                "针对新增功能，本文继续进行了补充测试。在线搜索模块主要测试关键词输入、搜索结果显示、TLS不可用时备用请求路径以及双击结果跳转情况；MV模块主要测试MV导入、列表恢复、播放异常提示和系统播放器兜底打开情况；换肤模块主要测试三种皮肤切换、程序重启后皮肤恢复以及左侧导航布局显示情况；删除模块主要测试本地音乐删除、MV删除以及数据库记录同步情况。测试结果表明，新增功能能够满足预期使用要求，界面能够及时刷新，数据库记录也能够保持一致。",
            ],
        )

    # 7) 结论补充
    ic = find_para_index(doc, lambda t: t.strip() == "结论")
    if ic >= 0:
        insert_red_before(
            doc,
            ic + 2 if ic + 2 < len(doc.paragraphs) else ic,
            [
                "在后续完善中，系统进一步加入了在线搜索、MV播放、换肤记忆和资源删除等功能，使播放器不再只是单一的本地音频播放工具，而是具备了更加完整的桌面音乐客户端特征。新增功能仍然遵循原有的模块化设计思路，通过独立页面、独立播放器对象和数据库表扩展等方式实现功能隔离，既保证了系统结构的清晰性，也提升了程序后期维护与扩展的便利性。",
            ],
        )

    doc.save(out_desktop)
    doc.save(out_desktop_ascii)
    try:
        doc.save(out_repo)
    except OSError as e:
        print("repo save skip:", e, file=sys.stderr)
    print("OK", out_desktop)
    print("OK", out_desktop_ascii)
    print("OK", out_repo)


if __name__ == "__main__":
    main()
